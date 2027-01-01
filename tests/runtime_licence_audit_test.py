import json
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'scripts'))
from runtime_licence_audit import create_audit

class LicenceAuditTest(unittest.TestCase):
    def test_committed_licence_texts_match_upstream_records(self):
        root=Path(__file__).resolve().parent.parent/'resources/licenses'
        records=json.loads((root/'SOURCES.json').read_text())
        self.assertEqual({r['file'] for r in records}, {'GPL-3.0-only.txt','LGPL-3.0-only.txt'})
        for record in records:
            data=(root/record['file']).read_bytes()
            self.assertGreater(len(data),7000)
            self.assertEqual(hashlib.sha256(data).hexdigest(),record['sha256'])
            self.assertTrue(record['url'].startswith('https://raw.githubusercontent.com/'))

    def test_actual_binaries_only_with_unknowns_visible(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp)
            paths={
                'bin/StringScaleTuner.exe':'application',
                'bin/Qt6Core.dll':'qt',
                'bin/avcodec-61.dll':'ffmpeg',
                'bin/vcruntime140.dll':'msvc-runtime',
                'bin/opengl32sw.dll':'mesa-llvmpipe',
                'bin/D3Dcompiler_47.dll':'microsoft-d3d-compiler',
                'bin/new-vendor.dll':'unclassified',
                'StringScaleTuner.app/Contents/Frameworks/QtCore.framework/Versions/A/QtCore':'qt',
            }
            for name in [*paths, 'notes.txt',
                         'StringScaleTuner.app/Contents/Frameworks/QtCore.framework/Versions/A/Resources/Info.plist',
                         'StringScaleTuner.app/Contents/Frameworks/QtCore.framework/Versions/A/_CodeSignature/CodeResources']:
                p=root/name;p.parent.mkdir(parents=True,exist_ok=True);p.write_bytes(b'fixture')
            report=create_audit(root,root/'audit.json')
            self.assertFalse(report['release_cleared'])
            self.assertTrue(report['pending'])
            self.assertEqual({p['path']:p['category'] for p in report['binaries']},paths)
            self.assertEqual(json.loads((root/'audit.json').read_text()),report)


class NativeRuntimeTest(unittest.TestCase):
    def test_only_reviewed_binaries(self):
        from runtime_licence_audit import verify_runtime
        pins = Path(__file__).resolve().parents[1]/'scripts/qt-6.8.3-runtime.json'
        for platform, hashes in json.loads(pins.read_text()).items():
            records = [dict(path=p,sha256=h) for p,h in hashes.items()]
            verify_runtime(records,platform,'6.8.3')
            for name in ['bin/avcodec-61.dll','plugins/multimedia/ffmpegmediaplugin.dll',
                         'bin/msvcp140.dll','bin/vcruntime140.dll','plugins/new.dll']:
                with self.assertRaises(ValueError):
                    verify_runtime(records+[dict(path=name,sha256='x')],platform,'6.8.3')
            with self.assertRaises(ValueError):
                verify_runtime(records[1:],platform,'6.8.3')
            with self.assertRaises(ValueError):
                verify_runtime(records,platform,'6.9.0')
            records[0]['sha256']='changed'
            with self.assertRaises(ValueError):
                verify_runtime(records,platform,'6.8.3')

    def test_prune_only_deployed_codecs(self):
        from runtime_licence_audit import prepare_native_runtime
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp)
            for platform,plugin,library,native in [
                ('windows-x64','plugins/multimedia/ffmpegmediaplugin.dll','bin/avcodec-61.dll','windowsmediaplugin.dll'),
                ('macos-arm64','StringScaleTuner.app/Contents/PlugIns/multimedia/libffmpegmediaplugin.dylib',
                 'StringScaleTuner.app/Contents/Frameworks/libavcodec.61.dylib','libdarwinmediaplugin.dylib')]:
                retained=(root/plugin).with_name(native)
                for path in [root/plugin,root/library,retained]:
                    path.parent.mkdir(parents=True,exist_ok=True)
                    path.write_bytes(b'fixture')
                prepare_native_runtime(root,platform)
                self.assertFalse((root/plugin).exists())
                self.assertFalse((root/library).exists())
                self.assertTrue(retained.is_file())


if __name__ == '__main__':
    unittest.main()

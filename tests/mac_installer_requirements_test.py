import plistlib
from pathlib import Path
import shutil
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))
from build_installer import build_mac


class MacInstallerRequirementsTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.stage = Path(temp.name) / 'stage'
        self.destination = Path(temp.name) / 'tuner.pkg'
        self.plist = self.stage / 'StringScaleTuner.app' / 'Contents' / 'Info.plist'
        self.plist.parent.mkdir(parents=True)

    def test_installer_uses_app_deployment_target(self):
        requirements = []

        def mac_tool(args, *, check):
            self.assertTrue(check)
            if args[:2] == ['productbuild', '--synthesize']:
                requirements.append(plistlib.loads(Path(args[3]).read_bytes()))
                Path(args[-1]).write_text('<installer-gui-script/>', encoding='utf-8')
            elif args[:2] == ['pkgutil', '--expand-full']:
                expanded = Path(args[-1])
                shutil.copytree(expanded.parent / 'payload',
                                expanded / 'StringScaleTuner-component.pkg' / 'Payload')

        with patch('build_installer.subprocess.run', side_effect=mac_tool):
            for minimum in ('12.0', '13', '13.0', '14.2.1'):
                with self.subTest(minimum=minimum):
                    self.plist.write_bytes(plistlib.dumps({'LSMinimumSystemVersion': minimum}))
                    build_mac(self.stage, self.destination, '1.0.0')
                    self.assertEqual(requirements.pop(), {'arch': ['arm64'], 'os': [minimum]})

    def test_invalid_app_deployment_target_fails_before_packaging(self):
        with patch('build_installer.subprocess.run') as mac_tool:
            for info in ({}, {'LSMinimumSystemVersion': ''}, {'LSMinimumSystemVersion': 13},
                         {'LSMinimumSystemVersion': 'newest'}):
                with self.subTest(info=info):
                    self.plist.write_bytes(plistlib.dumps(info))
                    with self.assertRaisesRegex(ValueError, 'LSMinimumSystemVersion'):
                        build_mac(self.stage, self.destination, '1.0.0')
            mac_tool.assert_not_called()


if __name__ == '__main__':
    unittest.main()

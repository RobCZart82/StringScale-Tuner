"""Inventory actual shipped runtime binaries without claiming legal clearance."""
from pathlib import Path
import hashlib
import json


def category(name):
    lower = name.lower()
    leaf = Path(name).name.lower()
    if leaf == 'stringscaletuner' or leaf == 'stringscaletuner.exe':
        return 'application'
    if 'ffmpeg' in leaf:
        return 'ffmpeg'
    if leaf in ('windowsmediaplugin.dll', 'libdarwinmediaplugin.dylib'):
        return 'qt'
    if '.framework/' in lower and '/qt' in lower or leaf.startswith(('qt6', 'libq')) or lower.startswith('plugins/') or '/plugins/' in lower:
        return 'qt'
    if leaf.startswith(('avcodec', 'avformat', 'avutil', 'swresample', 'swscale', 'libav', 'libsw')):
        return 'ffmpeg'
    if leaf.startswith(('msvcp', 'vcruntime', 'concrt')):
        return 'msvc-runtime'
    if leaf == 'd3dcompiler_47.dll':
        return 'microsoft-d3d-compiler'
    if leaf == 'opengl32sw.dll':
        return 'mesa-llvmpipe'
    return 'unclassified'


def create_audit(stage, destination):
    binaries=[]
    for path in sorted(stage.rglob('*')):
        if path.is_symlink() or not path.is_file():
            continue
        name=path.relative_to(stage).as_posix()
        # Framework executables have no extension, but must not include Headers,
        # plist files, signatures or resource data as executable components.
        if not is_binary(name):
            continue
        binaries.append(dict(path=name, category=category(name),
                             sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
    report=dict(schema_version=2, release_cleared=False, binaries=binaries,
                pending=['Verify the matching Qt source ZIP is attached to the public release'])
    destination.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
    return report


def is_binary(name):
    path = Path(name)
    framework, separator, version_path = name.partition('.framework/Versions/')
    framework_binary = (separator and len(version_path.split('/')) == 2
                        and path.name == Path(framework).name)
    return (path.suffix.lower() in {'.dll', '.dylib', '.exe', '.so', '.msi'}
            or framework_binary or name == 'StringScaleTuner.app/Contents/MacOS/StringScaleTuner')


def prepare_native_runtime(stage, platform):
    """Remove only the known Qt-deployed FFmpeg files before sealing the stage."""
    mac = platform == 'macos-arm64'
    base = stage / 'StringScaleTuner.app/Contents' if mac else stage
    plugins = base / ('PlugIns' if mac else 'plugins') / 'multimedia'
    libraries = base / ('Frameworks' if mac else 'bin')
    files = [plugins / ('libffmpegmediaplugin.dylib' if mac else 'ffmpegmediaplugin.dll')]
    for lib, major in [('avcodec', 61), ('avformat', 61), ('avutil', 59),
                       ('swresample', 5), ('swscale', 8)]:
        files.append(libraries / (f'lib{lib}.{major}.dylib' if mac else f'{lib}-{major}.dll'))
    for path in files:
        if stage.resolve() not in path.parent.resolve().parents:
            raise ValueError(f'Outside deployment stage: {path}')
    for path in files:
        path.unlink(missing_ok=True)


def verify_runtime(records, platform, qt_version):
    """Compare deployed libraries with the reviewed subset of build 169."""
    if qt_version != '6.8.3':
        raise ValueError('Review new Qt sources, notices and binary hashes before packaging')
    expected = json.loads(Path(__file__).with_name('qt-6.8.3-runtime.json').read_text())[platform]
    app = ('bin/StringScaleTuner.exe' if platform == 'windows-x64'
           else 'StringScaleTuner.app/Contents/MacOS/StringScaleTuner')
    actual = {r['path']: r.get('sha256') for r in records
              if is_binary(r['path']) and r['path'] != app}
    if actual != expected:
        changed = sorted(k for k in actual.keys() | expected.keys()
                         if k not in actual or k not in expected or actual[k] != expected[k])
        raise ValueError(f'Unexpected, missing or changed runtime files: {changed}')

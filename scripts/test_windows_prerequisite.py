"""Exercise the actual Inno prerequisite guard without changing the host runtime."""
from pathlib import Path
import subprocess
import tempfile

from build_installer import build_windows


def main():
    with tempfile.TemporaryDirectory(prefix='vc-check-') as tmp:
        root = Path(tmp)
        stage = root / 'stage'
        stage.mkdir()
        (stage / 'LICENSE').write_text('Installer prerequisite test only', encoding='ascii')
        installer = root / 'prerequisite-test.exe'
        # Require a deliberately unavailable v14 minor revision in this throwaway EXE.
        build_windows(stage, installer, '1.0.0', '1.0.0', None, '19.999.0')
        log = root / 'install.log'
        target = root / 'target'
        result = subprocess.run([str(installer), '/VERYSILENT', '/SUPPRESSMSGBOXES',
                                 '/NORESTART', '/SP-', f'/DIR={target}', f'/LOG={log}'], timeout=30)
        if result.returncode == 0 or target.exists() or not log.exists():
            raise RuntimeError('Setup failed to reject incompatible Microsoft runtime cleanly')
        if b'Microsoft Visual C++ v14 x64 runtime missing or outdated' not in log.read_bytes().replace(b'\0', b''):
            raise RuntimeError('Setup did not stop at the VC runtime check')
        print('Incompatible Visual C++ runtime blocked before installation')


if __name__ == '__main__':
    main()

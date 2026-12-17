"""Контрольный эксперимент: удалить проверку слабого ключа во временной копии."""
from pathlib import Path
import tempfile, shutil, subprocess

here = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory(prefix="timp-mutation-") as temp:
    copy = Path(temp)
    for name in ("src", "tests"):
        shutil.copytree(here / name, copy / name)
    shutil.copy2(here / "Makefile", copy / "Makefile")
    target = copy / "src/modAlphaCipher.cpp"
    code = target.read_text(encoding="utf-8")
    check = '''    if (zeros > shifts.size() / 2)
        throw cipher_error("Weak key");'''
    assert check in code
    target.write_text(code.replace(check, "    (void)zeros;"), encoding="utf-8")
    p = subprocess.run(["make", "-s", "test"], cwd=copy,
                       text=True, capture_output=True)
    print(p.stdout, end="")
    if p.returncode == 0 or "FAIL AKey_Weak" not in p.stdout or "passed: 47; failed: 1" not in p.stdout:
        raise SystemExit("Unexpected mutation check result")
    print("Контрольный вариант ожидаемо не прошёл тест; рабочие исходники не изменены.")

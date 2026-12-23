# Building seu884L

## English

The Windows x64 executable is built on Linux x86-64 using Python 3, GCC, GNU binutils with `i386pep` support and LLVM 19 (`libLLVM-19.so`). Run the following from a working copy of `src`.

```sh
python3 build_release.py
gcc -O2 -fshort-wchar -fno-strict-aliasing -fsanitize=undefined mock.c -lm -o mock
./mock
gcc -O2 -fshort-wchar -fno-strict-aliasing -fsanitize=undefined sync_test.c -lm -o sync_test
./sync_test
gcc -O2 -fshort-wchar -fno-strict-aliasing -fsanitize=undefined lcd_test.c -lm -o lcd_test
./lcd_test mock < ../seu-Iris.gif
```

The build produces `seu884L.exe`. Tests simulate USB and do not verify physical hardware. The reference comparison scripts additionally require Pillow and a local checkout of open-kb884l.

## Türkçe

Windows x64 derlemesi için Linux x86-64, Python 3, GCC, `i386pep` destekli GNU binutils ve LLVM 19 gerekir. Komutları `src` klasörünün çalışma kopyasında çalıştır. Derleme `seu884L.exe` üretir. Testler USB aktarımını simüle eder. Referans karşılaştırmaları için Pillow ve yerel open-kb884l kaynakları gerekir.

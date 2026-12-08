# NotDefteri

NotDefteri, Yazılım Geliştirme I dersi için C++20 ve CMake ile hazırlanan bir dönem projesidir. Proje geliştirme aşamasındadır.

`okul::Ogrenci` sınıfı öğrencinin numarasını, adını ve soyadını saklar. `gecerliMi()`, numaranın tam 9 rakamdan oluştuğunu ve adın boş olmadığını kontrol eder. Eşitlik (`==`) ve sıralama (`<=>`) yalnızca öğrenci numarasına dayanır. `<<` operatörü öğrenci bilgilerini `Kerim Yılmaz (000453752)` biçiminde yazdırır.

## Derleme ve çalıştırma

CLion'da proje klasörünü açıp `NotDefteri` hedefini çalıştırabilirsiniz. Windows terminalinde CMake 3.20 veya üzeri, Ninja ve C++20 derleyicisi erişilebilir olduğunda proje klasöründe şu komutları kullanabilirsiniz.

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\NotDefteri.exe
```

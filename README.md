# NotDefteri

NotDefteri, Yazılım Geliştirme I dersi için C++20 ve CMake ile hazırlanan bir dönem projesidir. Proje geliştirme aşamasındadır.

`okul::Ogrenci` sınıfı öğrencinin numarasını, adını ve soyadını saklar. `gecerliMi()`, numaranın tam 9 rakamdan oluştuğunu ve adın boş olmadığını kontrol eder. Eşitlik (`==`) ve sıralama (`<=>`) yalnızca öğrenci numarasına dayanır. `<<` operatörü öğrenci bilgilerini `Kerim Yılmaz (000453752)` biçiminde yazdırır.

`okul::Degerlendirme` soyut taban sınıfı, değerlendirmenin adını ve yüzde cinsinden ağırlığını saklar. Örneğin vizenin ağırlığı 40 ise ders notundaki payı %40'tır. Bu sınıftan türeyen `okul::Sinav`, `puan()` ile ham sınav puanını, `tur()` ile “Sınav” metnini döndürür.

`okul::Odev` ve `okul::Proje` de `Degerlendirme` sınıfından türer. Ödev puanı, her gecikme günü için ham puandan 10 puan düşülerek hesaplanır. En düşük sonuç 0'dır. Proje puanı, rapor puanının %40'ı ile sunum puanının %60'ının toplamıdır.

Sınıflar `cekirdek` kütüphanesinde derlenir. Hem `NotDefteri` uygulaması hem de `testler` hedefi bu kütüphaneyi kullanır. CTest ile çalışan `assert` testleri öğrenci bilgilerinin geçerliliğini, karşılaştırma ve yazdırma işlemlerini, sınavın özelliklerini, sanal çağrıları ve ödev ile proje puanlarının hesaplanmasını kontrol eder.

## Derleme, çalıştırma ve test

CLion'da proje klasörünü açıp `NotDefteri` hedefini çalıştırabilirsiniz. Windows terminalinde CMake 3.20 veya üzeri, Ninja ve C++20 derleyicisi erişilebilir olduğunda proje klasöründe şu komutları kullanabilirsiniz.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\NotDefteri.exe
ctest --test-dir build --output-on-failure
```

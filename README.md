# NotDefteri

NotDefteri, Yazılım Geliştirme I dersi için C++20 ve CMake ile hazırlanan bir dönem projesidir. Proje geliştirme aşamasındadır.

`okul::Ogrenci` sınıfı öğrencinin numarasını, adını ve soyadını saklar. `gecerliMi()`, numaranın tam 9 rakamdan oluştuğunu ve adın boş olmadığını kontrol eder. Eşitlik (`==`) ve sıralama (`<=>`) yalnızca öğrenci numarasına dayanır. `<<` operatörü öğrenci bilgilerini `Kerim Yılmaz (000453752)` biçiminde yazdırır.

`okul::Degerlendirme` soyut taban sınıfı, değerlendirmenin adını ve yüzde cinsinden ağırlığını saklar. Örneğin vizenin ağırlığı 40 ise ders notundaki payı %40'tır. Bu sınıftan türeyen `okul::Sinav`, `puan()` ile ham sınav puanını, `tur()` ile “Sınav” metnini döndürür.

`okul::Odev` ve `okul::Proje` de `Degerlendirme` sınıfından türer. Ödev puanı, her gecikme günü için ham puandan 10 puan düşülerek hesaplanır. En düşük sonuç 0'dır. Proje puanı, rapor puanının %40'ı ile sunum puanının %60'ının toplamıdır.

Puanlar ve değerlendirme ağırlıkları 0–100 aralığında sonlu sayılar olmalıdır. Ödevin gecikme günü sıfır veya pozitif olmalıdır. Kurucular geçersiz değerler için `std::invalid_argument` fırlatır.

`DersTanimi` ders kodunu, adını ve pozitif kredisini saklar. Birden fazla `DersKaydi` aynı tanımı paylaşabilir. Her kayıt kendi değerlendirmelerini tutar. Ders ortalaması, her değerlendirmenin `puan × ağırlık / 100` katkılarının toplamıdır.

`harfNotu()` ortalamayı iki ondalık basamağa yuvarlar. AA, BA, BB, CB, CC, DC, DD ve FD için alt sınırlar sırasıyla 90, 85, 80, 75, 70, 65, 60 ve 50'dir. 50'nin altı FF'dir. `Karne` aynı ders kodunu bir kez kabul eder. GANO, harf notu katsayılarının (AA için 4,0'dan FF için 0,0'a yarımşar puan) kredi ağırlıklı ortalamasıdır. Yalnızca değerlendirme ağırlıkları toplamı %100 olan dersler hesaba katılır. Böyle bir ders yoksa GANO 0'dır.

`NotDefteri` uygulaması ve CTest ile çalışan `assert` testleri `cekirdek` kütüphanesini kullanır. Örnek karnede Kerim Yılmaz'ın BILB2001 ortalaması 82,4, harf notu BB ve GANO'su 3,00'dır.

## Derleme, çalıştırma ve test

CLion'da proje klasörünü açıp `NotDefteri` hedefini çalıştırabilirsiniz. Windows terminalinde CMake 3.20 veya üzeri, Ninja ve C++20 derleyicisi erişilebilir olduğunda proje klasöründe şu komutları kullanabilirsiniz.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\NotDefteri.exe
ctest --test-dir build --output-on-failure
```

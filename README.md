# NotDefteri

NotDefteri, Yazılım Geliştirme I dersi için C++20 ve CMake ile hazırlanan bir öğrenci not yönetim sistemidir. Konsoldan öğrenci ve ders kaydı oluşturabilir, not girebilir, karne ve ders raporu alabilirsiniz. Veriler program çalıştığı sürece bellekte tutulur.

`okul::Ogrenci` sınıfı öğrencinin numarasını, adını ve soyadını saklar. `gecerliMi()`, numaranın tam 9 rakamdan oluştuğunu ve adın boş olmadığını kontrol eder. Eşitlik (`==`) ve sıralama (`<=>`) yalnızca öğrenci numarasına dayanır. `<<` operatörü öğrenci bilgilerini `Kerim Yılmaz (000453752)` biçiminde yazdırır.

`okul::Degerlendirme` soyut taban sınıfı, değerlendirmenin adını ve yüzde cinsinden ağırlığını saklar. Örneğin vizenin ağırlığı 40 ise ders notundaki payı %40'tır. Bu sınıftan türeyen `okul::Sinav`, `puan()` ile ham sınav puanını, `tur()` ile “Sınav” metnini döndürür.

`okul::Odev` ve `okul::Proje` de `Degerlendirme` sınıfından türer. Ödev puanı, her gecikme günü için ham puandan 10 puan düşülerek hesaplanır. En düşük sonuç 0'dır. Proje puanı, rapor puanının %40'ı ile sunum puanının %60'ının toplamıdır.

Puanlar ve değerlendirme ağırlıkları 0–100 aralığında sonlu sayılar olmalıdır. Ödevin gecikme günü sıfır veya pozitif olmalıdır. Kurucular geçersiz değerler için `std::invalid_argument` fırlatır.

`DersTanimi` ders kodunu, adını ve pozitif kredisini saklar. Aynı derse kayıtlı öğrencilerin `DersKaydi` nesneleri, `std::shared_ptr<const DersTanimi>` ile tek bir değişmez ders tanımını paylaşır. Her kayıt, kendi değerlendirmelerinin tek sahibidir (`std::unique_ptr<Degerlendirme>`). Ders ortalaması, her değerlendirmenin `puan × ağırlık / 100` katkılarının toplamıdır.

`harfNotu()` ortalamayı iki ondalık basamağa yuvarlar. AA, BA, BB, CB, CC, DC, DD ve FD için alt sınırlar sırasıyla 90, 85, 80, 75, 70, 65, 60 ve 50'dir. 50'nin altı FF'dir. `Karne` aynı ders kodunu bir kez kabul eder. GANO, harf notu katsayılarının (AA için 4,0'dan FF için 0,0'a yarımşar puan) kredi ağırlıklı ortalamasıdır. Yalnızca değerlendirme ağırlıkları toplamı %100 olan dersler hesaba katılır. Böyle bir ders yoksa GANO 0'dır.

`NotDefteri` öğrencileri kendi tek bağlı listemiz `Liste<Ogrenci>` içinde tutar. Listenin ilk düğümü ve her düğümün sonraki bağlantısı `unique_ptr` kullanır. Sahiplik almayan son düğüm işaretçisi sayesinde `ekleSona()` O(1) sürer. `ListeYineleyici`, `begin()` ve `end()` ile öğrenciler ekleme sırasına göre gezilir. Örneğin `for (const auto& ogrenci : defter.ogrenciler())` salt okunur erişim sağlar.

## Konsol menüsü

1. **Öğrenci ekle** her öğrenci için boş bir karne açar. Numara benzersiz, ad ve soyad dolu olmalıdır.
2. **Ders tanımla** kodu, adı ve kredisi verilen dersi ekler.
3. **Derse kaydet** öğrencileri ve dersleri listeler. Öğrenci numarası ve ders koduyla kayıt oluşturur.
4. **Not gir** mevcut ve kalan ağırlığı gösterir. Notlar ayrı ayrı eklenebilir. Toplamı %100'ün üzerine çıkaran giriş reddedilir ve önceki notlar korunur.
5. **Karne göster** boş derste “Henüz not girilmedi.” yazar. Ağırlıkları tamamlanmamış derste geçici ortalama ve kalan ağırlık gösterilir. Harf notu ağırlıklar tamamlandığında gösterilir. Tamamlanmış ders yoksa ekranda “GANO: Henüz hesaplanmadı.” yazar. Hesaplanan GANO sıfırsa `0.00` gösterilir.
6. **Ders raporu** kayıtlı öğrenci sayısını ve ortalaması tamamlananların sayısını ayrı verir. Sınıf ortalaması, en yüksek ve en düşük not yalnızca ağırlıkları %100 olan kayıtların ders ortalamalarından hesaplanır. Hiçbiri tamamlanmadıysa yeterli veri olmadığı bildirilir.
7. **Örnek veri yükle** üç öğrenci ve üç ders ekler. İkinci kez seçilirse kayıtlar tekrarlanmaz. Mevcut bir öğrenci numarası veya ders koduyla çakışırsa örneklerin hiçbiri eklenmez.

Program boş açılır. Menüden `7` ile örnekleri yükleyip `5` ile `000453752` numaralı Kerim Yılmaz'ın karnesini görebilirsiniz. BILB2001 ortalaması 82,4 ve harf notu BB'dir. MAT101 ağırlıkları henüz tamamlanmadığı için GANO 3,00'dır. Çıkmak için `0` seçilir.

## Derleme, çalıştırma ve test

CLion'da proje klasörünü açıp `NotDefteri` hedefini çalıştırabilirsiniz. Windows terminalinde CMake 3.20 veya üzeri, Ninja ve C++20 derleyicisi erişilebilir olduğunda proje klasöründe şu komutları kullanabilirsiniz.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\NotDefteri.exe
.\build\testler.exe
ctest --test-dir build --output-on-failure
```

Linux ve macOS terminalinde CMake 3.20 veya üzeri ve C++20 destekleyen GCC veya Clang ile aşağıdaki komutları kullanabilirsiniz.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/NotDefteri
./build/testler
ctest --test-dir build --output-on-failure
```

Uygulama ve `assert` tabanlı `testler` hedefi aynı `cekirdek` kütüphanesini kullanır.

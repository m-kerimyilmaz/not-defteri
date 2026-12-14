# NotDefteri

**Yazılım Geliştirme I (BILB2001) --- Dönem Projesi**

Karadeniz Teknik Üniversitesi --- Bilgisayar Bilimleri

2026-2027 Güz Dönemi

**Hazırlayan:** Muhammed Kerim Yılmaz --- 453752

**Öğretim üyesi:** Tolga Berber

## Proje belgeleri

- [Proje Raporu](docs/rapor.pdf)
- [UML Sınıf Diyagramı](docs/sinif-diyagrami.png)
- [Demo Videosu](https://yilmazkerim.com/not-defteri-demo.mp4)

## Proje tanımı

NotDefteri, Yazılım Geliştirme I (BILB2001) dersi için C++20 ve CMake 3.20+ ile hazırlanan bir öğrenci not yönetim sistemidir. Konsoldan öğrenci ve ders kaydı oluşturabilir, not girebilir, karne ve ders raporu alabilirsiniz. Veriler program çalıştığı sürece bellekte tutulur. Dosyaya kaydetme ve dosyadan yükleme (E6) geliştirilmemiştir.

`okul::Ogrenci` sınıfı öğrencinin numarasını, adını ve soyadını saklar. Z1 için kurucu doğrulaması esas alınır. Kurucu `gecerliMi()` ile numaranın tam 9 ASCII rakamından oluştuğunu ve ad ile soyadın her birinde boşluk dışında karakter bulunduğunu denetler. Geçersiz girdide `std::invalid_argument` fırlatır. Numara metin olarak saklandığı için baştaki sıfırlar korunur. Eşitlik (`==`) ve sıralama (`<=>`) yalnızca öğrenci numarasına dayanır. `<<` operatörü öğrenci bilgilerini `Kerim Yılmaz (000453752)` biçiminde yazdırır.

`okul::Degerlendirme` soyut taban sınıfı, değerlendirmenin adını ve yüzde cinsinden ağırlığını saklar. Örneğin vizenin ağırlığı 40 ise ders notundaki payı %40'tır. Bu sınıftan türeyen `okul::Sinav`, `puan()` ile ham sınav puanını, `tur()` ile “Sınav” metnini döndürür.

`okul::Odev` ve `okul::Proje` de `Degerlendirme` sınıfından türer. Ödev puanı, her gecikme günü için ham puandan 10 puan düşülerek hesaplanır. En düşük sonuç 0'dır. Proje puanı, rapor puanının %40'ı ile sunum puanının %60'ının toplamıdır.

Puanlar ve değerlendirme ağırlıkları 0-100 aralığında sonlu sayılar olmalıdır. Ödevin gecikme günü sıfır veya pozitif olmalıdır.

`DersTanimi` ders kodunu, adını ve pozitif kredisini saklar. Aynı derse kayıtlı öğrencilerin `DersKaydi` nesneleri, `std::shared_ptr<const DersTanimi>` ile tek bir değişmez ders tanımını paylaşır. Her kayıt, kendi değerlendirmelerinin tek sahibidir (`std::unique_ptr<Degerlendirme>`). Ders ortalaması, her değerlendirmenin `puan × ağırlık / 100` katkılarının toplamıdır.

`harfNotu()` ortalamayı iki ondalık basamağa yuvarlar. AA, BA, BB, CB, CC, DC, DD ve FD için alt sınırlar sırasıyla 90, 85, 80, 75, 70, 65, 60 ve 50'dir. 50'nin altı FF'dir. `Karne` aynı ders kodunu bir kez kabul eder. GANO, harf notu katsayılarının (AA için 4,0'dan FF için 0,0'a yarımşar puan) kredi ağırlıklı ortalamasıdır. Yalnızca değerlendirme ağırlıkları toplamı %100 olan dersler hesaba katılır. Tamamlanmış ders yoksa `hesaplananGano()` boş bir `std::optional`, `gano()` ise 0 döndürür. Bir öğrenci yalnızca FF almışsa `hesaplananGano()` hesaplanmış 0 değerini döndürür.

`NotDefteri` öğrencileri kendi tek bağlı listemiz `Liste<Ogrenci>` içinde tutar. Listenin ilk düğümü ve her düğümün sonraki bağlantısı `unique_ptr` kullanır. Sahiplik almayan son düğüm işaretçisi sayesinde `ekleSona()` O(1) sürer. `ListeYineleyici`, `begin()` ve `end()` ile öğrenciler ekleme sırasına göre gezilir. Örneğin `for (const auto& ogrenci : defter.ogrenciler())` salt okunur erişim sağlar.

## Ek puan özellikleri

- **E1 - Onur listesi.** Her çağrıda güncel karnelerden hesaplanan GANO ve öğrenci numarası çiftleri maksimum öbeğe eklenir. Eşit GANO değerlerinde büyük numara önce gelir. Tamamlanmış dersi olmayanlar dışarıda kalır, hesaplanan 0,00 listeye girer. Tepeye erişim O(1), çıkarma O(log n), vektör büyümesi dahil ekleme amortize O(log n) sürer. Karnelerin taranması ve GANO hesabına ek olarak m adayı öbeğe ekleyip ilk k öğrenciyi çıkarmanın maliyeti O((m + k) log(m + 1)) olur.
- **E2 - Alfabetik liste.** Bağlı listedeki öğrencilerin adresleri geçici ikili arama ağacına eklenir. Yardımcı tür soyadı, ad ve numarayı sırasıyla karşılaştırır. Metinlerde büyük/küçük harfe duyarlı UTF-8 bayt sırası kullanılır. Türkçe sözlük sıralaması uygulanmaz. Yüksekliği h olan ağaçta bir ekleme O(h), iç sıra gezinmesi O(n) sürer. Sıralı girdide yükseklik doğrusal olabilir ve ağacı kurmak O(n²) sürebilir.
- **E3 - Numarayla arama.** Öğrencilerin sahibi `Liste<Ogrenci>` olarak kalır. Hash tablosunun kovaları yalnızca gözlemci `const Ogrenci*` adresleri tutar. Aynı kovaya düşen numaralar ayrı zincirleme ile saklanır. Yük faktörü 1'i aşacaksa kapasite iki katına çıkar ve adresler yeniden dağıtılır. Öğrenci araması ortalama O(1), en kötü durumda O(n) sürer. Arama ekranındaki karne erişimi ayrıca doğrusal arama kullanır. Örnek veri aktarımında birleşik indeks önce hazırlanır, ardından liste düğümlerinin sahipliği adresleri korunarak aktarılır.
- **E4 - Özel istisnalar.** `NotDefteriHatasi`, `std::runtime_error` sınıfından türer. Geçersiz puan veya negatif gecikme gününde `GecersizNot`, zorunlu öğrenci kaydı bulunamadığında `OgrenciBulunamadi`, geçersiz ağırlık veya toplam ağırlık aşımında `AgirlikHatasi` fırlatılır. Menü üçünü de ortak taban sınıfı üzerinden yakalar. Öğrenci ve ders tanımı doğrulamaları `std::invalid_argument` kullanmaya devam eder.
- **E5 - Generic algoritmalar.** `sirala()` vektördeki her elemanı önceki sıralı bölümde yerine yerleştirir. Eşdeğer elemanların göreli sırasını koruyan eklemeli sıralama, sıralı girdide O(n), ortalama ve en kötü durumda O(n²) sürer. `filtrele()` vektörü bir kez dolaşır ve koşulu sağlayan elemanları aynı sırada yeni bir vektöre kopyalar. Sabit maliyetli koşul ve kopyalama için süre O(n), k eşleşme için sonuç alanı O(k) olur.

## Konsol menüsü

1. **Öğrenci ekle** her öğrenci için boş bir karne açar. Numara benzersiz, ad ve soyad dolu olmalıdır.
2. **Ders tanımla** kodu, adı ve kredisi verilen dersi ekler.
3. **Derse kaydet** öğrencileri ve dersleri listeler. Öğrenci numarası ve ders koduyla kayıt oluşturur.
4. **Not gir** mevcut ve kalan ağırlığı gösterir. Notlar ayrı ayrı eklenebilir. Toplamı %100'ün üzerine çıkaran giriş reddedilir ve önceki notlar korunur.
5. **Karne göster** boş derste “Henüz not girilmedi.” yazar. Ağırlıkları tamamlanmamış derste geçici ortalama ve kalan ağırlık gösterilir. Harf notu ağırlıklar tamamlandığında gösterilir. Tamamlanmış ders yoksa ekranda “GANO: Henüz hesaplanmadı.” yazar. Hesaplanan GANO sıfırsa `0.00` gösterilir.
6. **Ders raporu** kayıtlı öğrenci sayısını ve ortalaması tamamlananların sayısını ayrı verir. Sınıf ortalaması, en yüksek ve en düşük not yalnızca ağırlıkları %100 olan kayıtların ders ortalamalarından hesaplanır. Hiçbiri tamamlanmadıysa yeterli veri olmadığı bildirilir.
7. **Örnek veri yükle** üç öğrenci ve üç ders ekler. İkinci kez seçilirse kayıtlar tekrarlanmaz. Mevcut bir öğrenci numarası veya ders koduyla çakışırsa örneklerin hiçbiri eklenmez.
8. **Öğrencileri listele** öğrencileri ekleme sırasıyla gösterir.
9. **Dersleri listele** ders kodunu, adını ve kredisini gösterir.
10. **Öğrenci ara** numarayla bulunan öğrencinin kimliğini, ders sayısını ve GANO durumunu gösterir.
11. **Onur listesi** istenen sayıda öğrenciyi GANO sırasıyla gösterir.
12. **Alfabetik öğrenci listesi** öğrencileri soyadı, ad ve numara sırasıyla gösterir.
13. **Ortalamaya göre öğrenci listesi** seçilen dersin ağırlıklı ortalamasına göre azalan sırada gösterilir. Eşitlikte küçük öğrenci numarası önce gelir.
14. **Başarısız öğrenciler** seçilen derste FD veya FF alanları gösterir. Proje yönergesi ayrı bir başarısızlık sınırı vermediği için projede bu iki harf notu başarısızlık ölçütü olarak seçilmiştir.
15. **Harf notu dağılımı** AA'dan FF'ye her not için öğrenci sayısını ve toplamı gösterir.

13-15 numaralı raporlara yalnızca değerlendirme ağırlıkları toplamı %100'e ulaşmış ders kayıtları dahil edilir.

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

PowerShell’de Türkçe karakterler bozuk görünürse programı başlatmadan önce aynı oturumda şu komutları çalıştırabilirsiniz.

```powershell
chcp 65001
[Console]::InputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.UTF8Encoding]::new($false)
```

Linux ve macOS terminalinde CMake 3.20 veya üzeri ve C++20 destekleyen GCC veya Clang ile aşağıdaki komutları kullanabilirsiniz.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/NotDefteri
./build/testler
ctest --test-dir build --output-on-failure
```

Derleme ve çalışma testleri Windows üzerinde gerçekleştirilmiştir. Linux ve macOS komutları bu platformlarda denenmemiştir.

Uygulama ve `assert` tabanlı `testler` hedefi aynı `cekirdek` kütüphanesini kullanır.

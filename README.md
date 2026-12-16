# Malzeme Mühendisliği Laboratuvar Simülasyonu

Bu proje, C programlama dili kullanılarak geliştirilmiş konsol tabanlı bir termal malzeme deneyleri simülasyonudur. Kullanıcıdan mühendis adı ve laboratuvar sicil numarası alındıktan sonra, seçilen ısıl deney 8 farklı mühendislik malzemesi (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) için eş zamanlı olarak hesaplanır ve sonuçlar karşılaştırmalı bir **Deney Tutanağı** formatında sunulur.

## Özellikler
* **9 Farklı Termodinamik ve Isı Transferi Deneyi:**
  1. Isı Miktarı Deneyi ($Q = m \cdot c \cdot \Delta T$)
  2. Sıcaklık Değişimi Deneyi ($\Delta T = Q / (m \cdot c)$)
  3. Kütle Ölçümü Deneyi ($m = \rho \cdot V$)
  4. Isı Sığası Deneyi ($C = m \cdot c$)
  5. Boyca Uzama Deneyi ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$)
  6. Hacimce Genleşme Deneyi ($\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$)
  7. Isı İletimi Deneyi ($P = k \cdot A \cdot (T_1 - T_2) / d$)
  8. Isıtıcı Süresi Deneyi ($t = (m \cdot c \cdot \Delta T) / P$)
  9. Isıl Denge / Kalorimetre Deneyi ($T_{\text{son}}$)
* **Dinamik Bellek Yönetimi:** Her deney çalıştırıldığında sonuç dizisi `malloc` ile dinamik olarak tahsis edilir ve tutanak yazdırıldıktan sonra `free` ile belleğe iade edilir.
* **Pointer Aritmetiği ve Ternary Operatör:** Dizi erişimleri işaretçi aritmetiği (`*(sonuclar + i)`) ile, mutlak değer ve fiziksel durum yorumları ise üçlü (`? :`) operatör ile gerçekleştirilmiştir.
* **Girdi Doğrulama ve Hata Yönetimi:** Sıfıra bölme, negatif girilmemesi gereken fiziksel büyüklükler, sayı dışı karakter girişleri ve menü dışı seçimler kontrol edilerek kullanıcı uyarılır.

## Derleme ve Çalıştırma
```bash
gcc -Wall -Wextra avpproje.c -o avpproje
./avpproje

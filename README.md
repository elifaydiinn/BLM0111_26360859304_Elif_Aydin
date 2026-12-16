# Isı ve Malzeme Fiziği Simülasyonu

Bu proje, **BLM0111 Algoritmalar ve Programlama** dersi dönem sonu ödevi kapsamında C programlama dili kullanılarak geliştirilmiş bir termal fizik simülasyon uygulamasıdır.

Program, 8 farklı katı malzemenin (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) oda sıcaklığındaki fiziksel sabitlerini kullanarak 9 farklı ısı ve genleşme deneyini konsol üzerinden hesaplar ve sonuçları karşılaştırmalı olarak listeler.

## Yapılan Deneyler

1. **Isı Miktarı Deneyi:** $Q = m \cdot c \cdot \Delta T$
2. **Sıcaklık Değişimi Deneyi:** $\Delta T = \frac{Q}{m \cdot c}$
3. **Kütle Ölçümü Deneyi:** $m = \rho \cdot V$
4. **Isı Sığası Deneyi:** $C = m \cdot c$
5. **Boyca Uzama Deneyi:** $\Delta L = L_0 \cdot \alpha \cdot \Delta T$
6. **Hacimce Genleşme Deneyi:** $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$
7. **Isı İletimi Deneyi:** $H = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$
8. **Isıtıcı Süresi Deneyi:** $t = \frac{m \cdot c \cdot \Delta T}{P}$
9. **Isıl Denge (Kalorimetre) Deneyi:** $T_{\text{denge}} = \frac{m_1 c_1 T_1 + m_2 c_2 T_2}{m_1 c_1 + m_2 c_2}$

## Kullanılan Temel C Yapıları

* Fonksiyonlar ve `switch-case` tabanlı menü yapısı
* Pointer (işaretçi) aritmetiği ve dinamik bellek yönetimi (`malloc` / `free`)
* Kullanıcı girişleri için hata ve sıfıra bölme kontrolleri

## Derleme ve Çalıştırma

Herhangi bir C derleyicisi (GCC / Code::Blocks) ile derleyip çalıştırabilirsiniz:

```bash
gcc main.c -o simulasyon
./simulasyon

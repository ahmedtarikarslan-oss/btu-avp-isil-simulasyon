# 🔬 Malzeme Isıl Deneyleri Konsol Simülasyonu

**Bursa Teknik Üniversitesi** — Bilgisayar Mühendisliği Bölümü  
**Ders:** Algoritmalar ve Programlama (2026–2027 Güz Dönemi)  

---

## 📌 Proje Hakkında

Bu proje, bir malzeme mühendisinin laboratuvar ortamında **8 farklı malzeme** üzerinde **9 farklı ısıl deneyi** 
gerçekleştirmesini simüle eden, tamamen **C dili** ile geliştirilmiş konsol tabanlı bir uygulamadır.

Program açılışında mühendisin adı ve laboratuvar sicil numarası alınır; ardından yapılan tüm hesaplamalar kurumsal bir 
**"Deney Tutanağı"** formatında ekrana yazdırılır ve her deney sonunda en yüksek ile en düşük sonucu veren malzemeler 
otomatik olarak raporlanır.

---

## 🧪 Simülasyonda Yer Alan Malzemeler

Hesaplamalar oda sıcaklığındaki standart SI fiziksel sabitleri kullanılarak aşağıdaki 8 malzeme için eşzamanlı gerçekleştirilir (Suyun özgül ısısı $c_{su} = 4186\text{ J/kg}\cdot\text{K}$ sabit olarak tanımlanmıştır):

| İndis | Malzeme | Özgül Isı $c$ ($\text{J/kg}\cdot\text{K}$) | Özkütle $\rho$ ($\text{kg/m}^3$) | Boyca Uzama $\alpha$ ($1/\text{K}$) | Isı İletkenliği $k$ ($\text{W/m}\cdot\text{K}$) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **0** | Alüminyum | 900 | 2700 | $23 \times 10^{-6}$ | 237 |
| **1** | Bakır | 385 | 8960 | $17 \times 10^{-6}$ | 401 |
| **2** | Demir | 450 | 7870 | $12 \times 10^{-6}$ | 80 |
| **3** | Gümüş | 235 | 10490 | $19 \times 10^{-6}$ | 429 |
| **4** | Altın | 129 | 19300 | $14 \times 10^{-6}$ | 318 |
| **5** | Kurşun | 128 | 11340 | $29 \times 10^{-6}$ | 35 |
| **6** | Titanyum | 523 | 4510 | $8.6 \times 10^{-6}$ | 22 |
| **7** | Cam | 840 | 2500 | $9 \times 10^{-6}$ | 1.0 |

---

## ⚙️ Desteklenen Deneyler

1. **Isı Miktarı Deneyi:** $Q = m \cdot c \cdot \Delta T$ (Isı alma/verme durumu yorumlanır)
2. **Sıcaklık Değişimi Deneyi:** $\Delta T = \frac{Q}{m \cdot c}$
3. **Kütle Ölçüm Deneyi:** $m = \rho \cdot V$
4. **Isı Sığası Deneyi:** $C = \rho \cdot V \cdot c$
5. **Boyca Uzama Deneyi:** $\Delta L = L_0 \cdot \alpha \cdot \Delta T$ ve $L = L_0 + \Delta L$ ($\text{mm}$ ve $\text{m}$ hassasiyetli çıktı)
6. **Hacimce Genleşme Deneyi:** $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$ ($\text{cm}^3$ cinsinden çıktı)
7. **Isı İletimi Deneyi (Fourier Yasası):** $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$
8. **Isıtıcı Süresi Deneyi:** $t = \frac{m \cdot c \cdot \Delta T}{P}$ (Saniye ve `dakika:saniye` formatında çıktı)
9. **Isıl Denge (Kalorimetre) Deneyi:** $T_{son} = \frac{m_1 \cdot c \cdot T_1 + m_2 \cdot c_{su} \cdot T_2}{m_1 \cdot c + m_2 \cdot c_{su}}$

---

## 🛠️ Teknik Mimari ve Kullanılan Yapılar

* **Modüler Fonksiyon Tasarımı:** Her deney ayrı bir fonksiyon içerisinde hesaplanır; malzeme dizileri fonksiyonlara pointer olarak aktarılır.
* **Pointer Aritmetiği:** Proje kuralları gereği `struct` kullanılmamış, tüm dizi erişimleri köşeli parantez yerine pointer aritmetiği (`*(ptr + i)`) ile gerçekleştirilmiştir.
* **Dinamik Bellek Yönetimi:** Her deney sırasında 8 elemanlı sonuç dizisi `malloc`/`calloc` ile dinamik olarak tahsis edilir, `NULL` kontrolü yapılır ve işlem tamamlandığında `free` ile belleğe iade edilir.
* **Girdi Doğrulama ve Hata Yönetimi:**
  * Negatif olamayacak fiziksel büyüklükler (kütle, uzunluk, alan, hacim, kalınlık, güç) **ternary operatörü (`?:`)** ile mutlak değere dönüştürülür.
  * Sıfıra bölme hatalarına ($m=0$, $d=0$, $P=0$, $m_1=m_2=0$) ve menü dışı seçimlere karşı kullanıcı uyarılarak geçerli giriş istenir.

---

## 🚀 Derleme ve Çalıştırma

Projeyi bilgisayarınızda derlemek ve çalıştırmak için GCC derleyicisini kullanabilirsiniz:

```bash
# Depoyu klonlayın
git clone [https://github.com/](https://github.com/)[kullanici-adin]/[depo-adi].git
cd [depo-adi]

# Kaynak kodu derleyin
gcc main.c -o deney_simulasyonu

# Programı çalıştırın
./deney_simulasyonu




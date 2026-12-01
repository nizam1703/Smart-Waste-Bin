# Smart Waste Bin Berbasis IoT

Prototipe tempat sampah pintar menggunakan ESP32. Sistem membuka tutup secara otomatis dan mengirimkan data kepenuhan serta pembacaan sensor MQ-135 ke dashboard Blynk.

## Fitur
- Mengukur perkiraan kepenuhan menggunakan HC-SR04.
- Membuka dan menutup tutup menggunakan sensor IR dan servo SG90.
- Indikator LED hijau dan merah.
- Peringatan buzzer.
- Membaca perubahan nilai sensor MQ-135.
- Monitoring melalui Blynk Cloud.

## Komponen
ESP32 DevKit V1, HC-SR04, sensor IR Obstacle, MQ-135, servo SG90, LED hijau, LED merah, buzzer aktif, resistor, kabel jumper, dan catu daya 5 V untuk servo.

## Pemetaan Pin

| Komponen | ESP32 |
|---|---:|
| HC-SR04 Trig | GPIO 23 |
| HC-SR04 Echo | GPIO 19 |
| IR OUT | GPIO 27 |
| Servo Signal | GPIO 18 |
| MQ-135 AO | GPIO 34 |
| LED Hijau | GPIO 26 |
| LED Merah | GPIO 25 |
| Buzzer | GPIO 32 |

## Datastream Blynk

| Virtual Pin | Data | Rentang |
|---|---|---:|
| V0 | Persentase kepenuhan | 0–100% |
| V1 | Nilai ADC MQ-135 | 0–4095 |

Pengiriman data dilakukan setiap 2 detik. Panduan pembuatan template dan dashboard tersedia di [BLYNK_SETUP.md](BLYNK_SETUP.md).

## Persiapan
1. Instal [Arduino IDE](https://www.arduino.cc/en/software).
2. Instal board **ESP32 by Espressif Systems** melalui Boards Manager.
3. Instal library **Blynk** dan **ESP32Servo** melalui Library Manager.
4. Buka `Smart_Waste_Bin.ino`.

## Konfigurasi
Isi kredensial Blynk dan Wi-Fi di bagian atas program:

```cpp
#define BLYNK_TEMPLATE_ID "ISI_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Waste Bin"
#define BLYNK_AUTH_TOKEN "ISI_AUTH_TOKEN"

char ssid[] = "NAMA_WIFI";
char pass[] = "PASSWORD_WIFI";
```

Jangan memasukkan Auth Token atau password Wi-Fi asli ke repository publik.

## Upload Program
1. Hubungkan ESP32 menggunakan kabel USB data.
2. Pilih board dan port yang sesuai.
3. Klik **Verify**, kemudian **Upload**.
4. Buka Serial Monitor dengan baud rate **115200**.
5. Pastikan perangkat terhubung ke Wi-Fi dan Blynk.

## Cara Kerja
Sensor IR mendeteksi tangan di dekat tempat sampah dan memerintahkan servo membuka tutup. Setelah tangan tidak lagi terdeteksi selama waktu yang ditentukan, tutup menutup kembali.

HC-SR04 mengukur jarak permukaan sampah. Program mengubah jarak menjadi perkiraan persentase kepenuhan. LED merah menyala ketika kepenuhan mencapai 80%, sedangkan LED hijau menyala saat belum mencapai ambang tersebut. Buzzer aktif jika tempat sampah penuh atau nilai MQ-135 melewati ambang.

## Pengaturan yang Dapat Disesuaikan
- `TINGGI_KOSONG = 15.1`: jarak acuan saat tempat sampah kosong, dalam cm.
- `AMBANG_PENUH = 80.0`: batas kepenuhan untuk indikator merah dan buzzer.
- `AMBANG_GAS = 4096`: perlu disesuaikan setelah kalibrasi. Karena pembacaan ADC ESP32 umumnya 0–4095, nilai 4096 tidak akan tercapai sehingga alarm gas tidak akan aktif pada pengaturan ini.
- `SUDUT_TUTUP = 90` dan `SUDUT_BUKA = 20`: sesuaikan dengan mekanisme tutup.

## Catatan Keselamatan
- Echo HC-SR04 harus menggunakan pembagi tegangan sebelum GPIO 19; jangan masukkan 5 V langsung ke ESP32.
- Sesuaikan keluaran analog MQ-135 jika berpotensi melebihi 3,3 V.
- Gunakan catu daya 5 V yang memadai untuk servo dan satukan GND catu daya servo dengan GND ESP32.
- Pastikan kabel tidak menghalangi gerakan tutup.
- MQ-135 menampilkan nilai mentah sensor, bukan pengukuran ppm yang terkalibrasi.

## Struktur Repository

```text
Smart_Waste_Bin/
├── README.md
├── BLYNK_SETUP.md
└── Smart_Waste_Bin.ino
```

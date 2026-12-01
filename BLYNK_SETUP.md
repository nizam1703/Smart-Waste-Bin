# Panduan Setup Blynk – Smart Waste Bin

## 1. Membuat Template
1. Buka https://blynk.cloud/ lalu login.
2. Masuk ke **Developer Zone → My Templates → New Template**.
3. Isi nama **Smart Waste Bin**, hardware **ESP32**, dan koneksi **WiFi**.
4. Simpan template.

## 2. Membuat Datastream
Buka **Datastreams**, lalu buat dua Virtual Pin berikut.

| Pengaturan | V0 | V1 |
|---|---|---|
| Name | Kepenuhan Sampah | Sensor Gas MQ135 |
| Data Type | Integer | Integer |
| Min | 0 | 0 |
| Max | 100 | 4095 |
| Unit | % | Raw |

## 3. Membuat Dashboard
1. Buka **Web Dashboard** pada template.
2. Tambahkan widget **Gauge**, hubungkan ke V0, lalu atur rentang 0–100.
3. Tambahkan **Value Display** atau **Label**, hubungkan ke V1.
4. Simpan dashboard.

## 4. Membuat Device dan Mengambil Token
1. Buka **Devices → Add New Device / Create New Device**.
2. Pilih **From Template**, lalu pilih Smart Waste Bin.
3. Beri nama perangkat, misalnya Smart Waste Bin ESP32.
4. Buka detail perangkat dan salin **Auth Token**.
5. Catat juga **Template ID** dan **Template Name** dari template.

## 5. Menghubungkan ke Arduino IDE
Pasang library **Blynk** dan **ESP32Servo** melalui Library Manager Arduino IDE. Isi konfigurasi pada file `.ino`:

```cpp
#define BLYNK_TEMPLATE_ID "ISI_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Waste Bin"
#define BLYNK_AUTH_TOKEN "ISI_AUTH_TOKEN"

char ssid[] = "NAMA_WIFI";
char pass[] = "PASSWORD_WIFI";
```

Gunakan Wi-Fi 2.4 GHz. Jangan mengunggah Auth Token atau password Wi-Fi ke repository publik.

## 6. Menjalankan
1. Pilih board ESP32 dan port yang benar.
2. Klik Verify, lalu Upload.
3. Buka Serial Monitor dengan baud rate 115200.
4. Pastikan ESP32 tersambung ke Wi-Fi dan Blynk.
5. Buka dashboard. Data dikirim setiap 2 detik.

## 7. Data yang Ditampilkan
- **V0:** perkiraan persentase kepenuhan dari 0–100%.
- **V1:** nilai ADC mentah MQ-135 dari 0–4095. Nilai ini bukan ppm atau hasil pengukuran gas terkalibrasi.

## Troubleshooting
Jika data tidak muncul, periksa koneksi internet, Auth Token, Template ID, nama/password Wi-Fi, datastream V0/V1, dan hubungan widget ke datastream.

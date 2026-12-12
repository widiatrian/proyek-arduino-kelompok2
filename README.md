## proyek-arduino-kelompok2
Proyek Kelompok 2 mata kuliah Organisasi dan Arsitektur Komputer berupa sistem jembatan angkat otomatis berbasis Arduino. Menggunakan sensor pendeteksi kapal, motor penggerak jembatan, dua palang otomatis, lampu lalu lintas sebagai sinyal kapal, dan buzzer sebagai indikator suara.

## Tujuan Proyek

1. Menerapkan konsep sistem kendali berbasis mikrokontroler Arduino.
2. Mengimplementasikan sensor untuk mendeteksi keberadaan kapal.
3. Mengotomatisasi mekanisme pengangkatan dan penurunan jembatan.
4. Mengendalikan dua palang pintu untuk mengatur akses kendaraan.
5. Menggunakan lampu lalu lintas dan buzzer sebagai indikator visual dan suara.

## Komponen yang Digunakan

1. Arduino sebagai pusat kendali sistem.
2. Sensor pendeteksi kapal.
3. Motor servo atau aktuator penggerak jembatan.
4. Dua palang pintu otomatis.
5. Lampu lalu lintas sebagai sinyal pengaturan kapal.
6. Buzzer sebagai indikator suara.
7. Kabel jumper dan komponen pendukung lainnya.

## Cara Kerja Sistem

1. **Kondisi Normal:** Jembatan berada pada posisi turun, kedua palang terbuka, dan sistem berada dalam kondisi siaga.
2. **Deteksi Kapal:** Sensor mendeteksi keberadaan kapal yang akan melintas.
3. **Pengamanan Perlintasan:** Kedua palang otomatis menutup untuk menghentikan kendaraan yang akan melintas.
4. **Sinyal Kapal:** Lampu lalu lintas memberikan sinyal hijau dan buzzer berbunyi sebagai indikator.
5. **Jembatan Terangkat:** Mekanisme jembatan bergerak ke posisi terangkat sehingga kapal dapat melintas.
6. **Kembali ke Kondisi Normal:** Setelah kapal selesai melintas, jembatan diturunkan, kedua palang dibuka kembali, dan sistem kembali ke kondisi awal.

## Teknologi yang Digunakan

- **Mikrokontroler:** Arduino
- **Bahasa Pemrograman:** C/C++ (Arduino)
- **Platform Pengembangan:** Arduino IDE

## Struktur Repository

```text
kelompok-2/
├── README.md
└── main.ino
```

## Anggota Kelompok 2

| No. | Nama | NIM |
|:---:|---|---|
| 1 | Bebi Nazwa Ramadhania | 261402020 |
| 2 | Widi Atrian | 261402125 |
| 3 | Syifa Syakhira Villiani | 261402082 |
| 4 | Elita Anastasya Turnip | 261402085 |
| 5 | Indah Nadya Putri Nasution | 261402008 |
| 6 | Marcel Sianroha Putra Siagian | 261402063 |
| 7 | Aldrinz Febrian Lumbantobing | 261402142 |
| 8 | Israfil Haque | 261402109 |

---

**Mata Kuliah:** Organisasi dan Arsitektur Komputer  
**Kelompok:** 2  
**Tahun:** 2026

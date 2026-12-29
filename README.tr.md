# EvRota — İnternetsiz Akıllı Ev Prototipi

EvRota, ESP32'nin kendi Wi-Fi ağını açtığı ve aynı ağdaki telefondan GPIO çıkışını kontrol ettiğin yerel bir akıllı ev demosudur. Bulut hesabı, sunucu veya ücretli API istemez.

## Gerekenler
- ESP32 DevKit (klasik ESP32)
- Deneme için LED ve 220 Ω–1 kΩ direnç
- USB kablo

## Bağlantı ve çalıştırma
LED anotunu GPIO26'ya direnç üzerinden, katodunu GND'ye bağla. PlatformIO ile bu klasörü açıp derle ve karta yükle. Telefonda `EvRota-ESP32` ağına bağlan; kaynakta tanımlı parolayı kullan. Tarayıcıda `http://192.168.4.1` adresini aç.

## Güvenlik ve sınırlar
GPIO yalnızca sinyal çıkışıdır; motor, pompa veya şebeke gerilimli cihazı doğrudan bağlama. Röle/ yük sürmek için uygun, yalıtımlı ve düşük gerilimli sürücü kullan. Bu prototipe 220 V bağlama. AP parolasını `src/main.cpp` içinde değiştir. Donanımda yükleme ve test yapılmadı.

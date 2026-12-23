# seu884L Studio

[Türkçe](#türkçe) · [English](#english)

## Türkçe

Havit KB884L klavye için bağımsız Windows RGB ve LCD stüdyosu. Geliştirici [seumakesbetter](https://github.com/seumakesbetter).

![Efekt Stüdyo](tasarim/EfektStudio.png)

![Ayarlar](tasarim/Ayarlar-1.1.0.png)

### Özellikler

- 38 aydınlatma modu, üç renkli paletler ve Efekt Stüdyo ile iki animasyonu karıştırma
- Sekiz üst katman, üç hızlı profil ve canlı klavye önizlemesi
- Ekran ve sistem sesi senkronizasyonu, tuş tepkileri ve klavye oyunları
- 160 × 96 LCD için GIF düzenleme ve yükleme
- USB yeniden bağlandığında sürekli aydınlatmayı sürdürme
- Türkçe, İngilizce, Almanca, İspanyolca ve Fransızca arayüz
- Sistem tepsisi, isteğe bağlı Windows başlangıcı ve görünüm ayarları

### Kurulum

GitHub Releases bölümünden Windows x64 paketini indirip çıkar. `seu884L.exe` dosyasını aç. USB üzerinden tek bir KB884L bağla. Diğer RGB uygulamalarını kapat. Ayarlar → Bilgisayara kur seçeneği uygulamayı kullanıcı klasörüne kopyalar ve Başlat menüsüne kısayol ekler. Windows ile başlat seçeneği ayrıca açılır.

EXE imzasızdır. Güvenlik uyarısı görürsen çalıştırma veya güvenlik istisnası ekleme. Fiziksel yeniden bağlanma ve Windows kurulum doğrulaması bekleniyor.

### Kullanım

Bir animasyon seç, renk ve hız ayarlarını düzenle, ardından Sürekli uygula düğmesine bas. Efekt Stüdyo'da iki efekt seçip karışımı ayarlayabilirsin. LCD Studio'da GIF seçip Klavyeye yükle düğmesini kullan. Yükleme mevcut LCD içeriğini değiştirir. Aktarım sırasında USB kablosunu çıkarma.

### Kaynak koddan derleme

Gereksinimler ve testler [BUILD.md](BUILD.md) içinde bulunur. Lisans bilgileri [LICENSE](LICENSE) dosyasındadır. Proje, Havit ile bağlantılı olmayan bağımsız bir çalışmadır.

## English

An independent Windows RGB and LCD studio for the Havit KB884L keyboard by [seumakesbetter](https://github.com/seumakesbetter).

### Features

- 38 lighting modes, three-color palettes and two-effect blending in Effect Studio
- Eight overlays, three quick profiles and live keyboard preview
- Screen and system audio synchronization, reactive lighting and keyboard games
- GIF editing and upload for the 160 × 96 LCD
- Continuous lighting resumes after USB reconnection
- Turkish, English, German, Spanish and French interface
- System tray controls, optional Windows startup and appearance settings

### Installation

Download and extract the Windows x64 package from GitHub Releases. Open `seu884L.exe` with one KB884L connected over USB. Close other RGB applications. Settings → Install on PC copies the application to the current user's application data folder and creates a Start menu shortcut. Windows startup can be enabled separately.

The executable is unsigned. If a security warning appears, stop and avoid adding security exceptions. Physical reconnection and Windows installation verification remain pending.

### Usage

Choose an animation, adjust its colors and speed, then select Apply continuously. Effect Studio blends two animations. In LCD Studio, choose a GIF and upload it to the keyboard. Uploading replaces the existing LCD content. Keep USB connected during transfer.

### Build and license

See [BUILD.md](BUILD.md) for build requirements and tests. The project uses the MIT license, included in [LICENSE](LICENSE). This independent project is not affiliated with Havit.

### Credits / Katkılar

Protocol reference and upstream MIT notices are from [open-kb884l](https://github.com/noobaly-original/open-kb884l).

# yoRadio บน CYD 2.8" (ESP32-2432S028R)

Fork ส่วนตัวของ [e2002/yoradio](https://github.com/e2002/yoradio) ที่แท็ก `v0.9.693` —
เพิ่มเฉพาะ "ค่าบอร์ด" ให้จอ Cheap Yellow Display 2.8" ทำงานครบ (จอ + ทัช + ลำโพงบนบอร์ด)

ซอร์สโค้ดส่วนอื่นไม่ถูกแก้เลย ทุกอย่างทำผ่าน `myoptions.h` / `mytheme.h` / `playlist.csv`
ทำให้อัปเดตตาม upstream ได้ง่าย

| | |
|---|---|
| บอร์ด | ESP32-2432S028R (CYD 2.8", จอ ILI9341 240×320 + ทัช XPT2046) |
| ชิป | ESP32-WROOM-32, 4 MB flash, ไม่มี PSRAM บนชิป (แต่เปิด PSRAM option ไว้ตาม tutorial) |
| เสียง | DAC ภายในชิป → ลำโพง/แอมป์บนบอร์ด (ไม่ต้องต่อโมดูลเพิ่ม) |
| ทดสอบบนบอร์ดจริง | ตามขั้นตอนในเอกสารนี้ ผู้ทำเคยแฟลชและใช้งานได้ (จอ/ทัช/เสียง/WebUI) |

> ค่า `myoptions.h`, `mytheme.h` มาจากชุดไฟล์ของ **Levente Daradici** (ผู้แก้ปัญหา CYD ให้ yoRadio)
> ธีมสีมาจาก **LazyDays Creation** — ไม่ใช่ผลงานของเจ้าของ fork นี้

---

## 1. ต่างจาก upstream ตรงไหน

| ไฟล์ | สถานะ | ทำอะไร |
|---|---|---|
| `yoRadio/myoptions.h` | **เพิ่มใหม่** | กำหนดรุ่นจอ, พิน, ทัช, DAC ภายใน, ค่าคาลิเบรตทัช |
| `yoRadio/mytheme.h` | **เพิ่มใหม่** | ธีมสีหน้าจอ (พื้นดำ ตัวอักษรเหลือง/ฟ้า) |
| `yoRadio/src/displays/conf/displayILI9341conf_custom.h` | **เพิ่มใหม่** | แทนไอคอนที่จอ CYD แสดงไม่ได้ด้วยข้อความ (`IP …`, `VOL …`, `WiFi …`) |
| `yoRadio/data/data/playlist.csv` | **เพิ่มใหม่** | สถานีวิทยุไทย 36 สถานี |
| `extras/core3-mbedtls-shim/` | **เพิ่มใหม่** | ไฟล์ช่วยคอมไพล์ **เฉพาะ** เมื่อใช้ ESP32 core 3.x (ดูข้อ 4.6) |
| `CYD-2.8.md` | **เพิ่มใหม่** | เอกสารนี้ |

ไฟล์อื่นทั้งหมดเหมือน `v0.9.693` เป๊ะ — `myoptions.h`/`mytheme.h` เป็นกลไกที่มีอยู่แล้วใน yoRadio
(ถ้าไม่มีไฟล์นี้จะใช้ค่า default ของโปรเจกต์) จึงไม่ต้อง patch โค้ด

---

## 2. พินของบอร์ด CYD 2.8" ที่โปรเจกต์นี้ใช้

| หน้าที่ | GPIO | หมายเหตุ |
|---|---|---|
| จอ SPI (HSPI) | MOSI 13, MISO 12, SCK 14 | ใช้ bus HSPI แยกจากทัช |
| จอ CS / DC / RST | 15 / 2 / -1 | RST ต่อกับ EN ของบอร์ด ไม่ต้องใช้พิน |
| Backlight | 21 | PWM หรี่แสงได้, **active LOW** (`LED_INVERT`) |
| ทัช SPI (VSPI) | SCK 25, MISO 39, MOSI 32, CS 33 | XPT2046 |
| ลำโพง | DAC GPIO26 | เสียง mono ออกทั้ง DAC1 (25) และ DAC2 (26) — ดูข้อ 7.5 |
| LED RGB | 4, 16, 17 | 17 ถูกใช้เป็น `LED_BUILTIN` ด้วย |
| LDR (แสงสว่าง) | 34 | ปิดไว้ใน `myoptions.h` |

---

## 3. `myoptions.h` — ทีละบรรทัด

```c
#define DSP_MODEL           DSP_ILI9341   // จอ CYD 2.8" เป็น ILI9341 (บางล็อตเป็น ST7789 -> ดูข้อ 7.1)
#define DSP_HSPI            true          // จอใช้ HSPI เว้น VSPI ไว้ให้ทัช
#define LED_INVERT          true          // backlight ของ CYD กลับด้าน (LOW = สว่าง)
#define TFT_CS              15
#define TFT_DC              2
#define TFT_RST             -1            // ต่อกับ EN ของบอร์ด
#define LED_BUILTIN         17            // LED RGB สีน้ำเงินบนบอร์ด
#define BRIGHTNESS_PIN      21            // ขา backlight สำหรับ PWM
#define I2S_INTERNAL        true          // ใช้ DAC ในชิป ไม่ต้องต่อโมดูล I2S ภายนอก
#define PLAYER_FORCE_MONO   true          // ลำโพงบอร์ดเป็น mono
#define TS_MODEL            TS_MODEL_XPT2046
#define TS_SPIPINS          25, 39, 32    // SCK, MISO, MOSI ของทัช
#define TS_CS               33
#define TS_X_MIN 450  TS_X_MAX 3820       // ค่าดิบจากการคาลิเบรต (ดูข้อ 7.2)
#define TS_Y_MIN 620  TS_Y_MAX 3830
#define AUTOBACKLIGHT_MAX   1024          // ช่วง PWM สูงสุดของ brightness
```

ค่าที่ **ปิด** ไว้โดยตั้งใจ: `I2S_DOUT/I2S_BCLK/I2S_LRC` (ไม่ใช้ I2S ภายนอก),
`IR_PIN` (ไม่ใช้รีโมท), `LIGHT_SENSOR` (ไม่ใช้ปรับแสงอัตโนมัติ — เปิดได้ถ้าต้องการ)

---

## 4. วิธี build (Arduino IDE)

### 4.1 ติดตั้ง core

1. Arduino IDE 2.x → Preferences → Additional boards manager URLs:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. Boards Manager → ติดตั้ง **esp32 by Espressif Systems เวอร์ชัน 2.0.14**
   (ห้ามใช้ 3.x ถ้าไม่ทำข้อ 4.6 — โค้ด `AsyncWebServer` ที่ฝังมาเรียก API ของ mbedTLS 2.x)

### 4.2 ไลบรารี (Library Manager)

- Adafruit GFX Library
- Adafruit ILI9341
- Adafruit Touchscreen (dependency ของ XPT2046)
- XPT2046_Touchscreen

> ถ้าทำตาม tutorial เดิมที่ลง Adafruit TSC2007 / STMPE610 มาด้วยก็ไม่เสียหาย โค้ดจะไม่เรียกใช้

### 4.3 ตั้งค่าบอร์ด

| เมนู | ค่า |
|---|---|
| Board | ESP32 Dev Module |
| Flash Size | 4MB (32Mb) |
| Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** |
| PSRAM | Enabled (บอร์ดนี้ไม่มี PSRAM จริง แต่ tutorial ใช้ค่านี้และทำงานได้) |
| Upload Speed | 921600 (ลดเหลือ 115200 ถ้าแฟลชไม่เสถียร) |

### 4.4 อัปโหลดโค้ด

เปิด `yoRadio/yoRadio.ino` → Upload
ถ้าขึ้น `Connecting....` ค้าง ให้กดปุ่ม **BOOT** บนบอร์ดค้างไว้จนเริ่มเขียน

### 4.5 อัปโหลดไฟล์ข้อมูลลง SPIFFS

ต้องมีปลั๊กอิน **ESP32 Sketch Data Upload** (ESP32FS) วางไว้ที่
`Documents\Arduino\tools\ESP32FS\tool\esp32fs.jar` แล้วรีสตาร์ท IDE

1. เปิด sketch `yoRadio.ino`
2. Tools → ESP32 Sketch Data Upload
3. จะได้ `playlist.csv` และโฟลเดอร์ `www/` อยู่บน SPIFFS

ทางเลือกถ้าไม่ใช้ปลั๊กอิน: ใช้ `arduino-cli` + `mklittlefs` สร้างอิมเมจจาก `yoRadio/data/`
แล้วแฟลชที่ offset `0x3D0000` (พาร์ทิชัน 128 KB ตาม `min_spiffs.csv`) หรือใช้หน้า SPIFFS Editor ในเว็บ

### 4.6 ถ้าใช้ ESP32 core 3.x (ไม่บังคับ)

`src/AsyncWebServer/AsyncWebSocket.cpp` เรียก `mbedtls_sha1_starts_ret()` ซึ่งถูกถอดออกใน mbedTLS 3
ให้ copy โฟลเดอร์ `extras/core3-mbedtls-shim/mbedtls/` ไปวางเป็น
`yoRadio/src/AsyncWebServer/mbedtls/` **ก่อน** build (ตามด้วย `sha1.h` + `compat-2.x.h` ในโฟลเดอร์เดียวกัน)
ถ้าใช้ core 2.0.14 **อย่าวาง** ไฟล์ชุดนี้ จะคอมไพล์ไม่ผ่าน

---

## 5. ตั้งค่าครั้งแรก

1. บูตครั้งแรกบอร์ดจะสร้าง Wi-Fi ชื่อ **`yoRadioAP`** (ไม่มีรหัส)
2. ต่อแล้วเปิด **http://192.168.4.1**
3. ใส่ชื่อ/รหัส Wi-Fi บ้าน → Save → บอร์ดรีสตาร์ทและต่อ Wi-Fi เอง
4. ดู IP ใหม่บนจอ (หรือชื่อ mDNS `yoradio-xxxxxx.local`)
5. ตั้งเวลา: ช่อง **Timezone / NTP**
   - NTP server: `time.navy.mi.th` (หรือ `pool.ntp.org`)
   - Hours: `7`, Minutes: `0` → Apply
   - ค่าเริ่มต้นของ yoRadio คือ UTC+3 จึงต้องตั้งเองทุกครั้งหลัง `reset`

---

## 6. แฟลชไฟล์ `.bin` สำเร็จรูป (ไม่ต้อง build เอง)

ไฟล์อิมเมจรวม 4 MB อยู่ในหน้า **Releases** ของ repo นี้ (ถ้ามี) หรือสร้างเองจากขั้นตอนข้อ 4

| ไฟล์ | offset | ผล |
|---|---|---|
| `yoRadio_CYD_2.8_merged.bin` (4 MB) | `0x0` | เขียนทับทั้งชิป: bootloader + partition + app + SPIFFS — **ค่า Wi-Fi และการตั้งค่าหายหมด** |
| `yoRadio.ino.bin` | `0x10000` | อัปเดตแค่ตัวโปรแกรม — ค่า Wi-Fi / playlist / ตั้งค่าเดิมอยู่ครบ (ต้องมีพาร์ทิชัน min_spiffs อยู่แล้ว) |

แฟลชผ่านเว็บได้ที่ <https://esptool.spacehuhn.com/> (Add file → ใส่ address → Program)
หรือ `esptool.py write_flash 0x0 yoRadio_CYD_2.8_merged.bin`

หลังแฟลชแบบ merged ต้องตั้ง Wi-Fi ใหม่ทั้งหมด (ข้อ 5)

---

## 7. ปัญหาที่เจอ / วิธีแก้

### 7.1 จอขาว จอดำ หรือสีเพี้ยน
CYD 2.8" มีสองพาเนลสลับกัน: **ILI9341** (ส่วนใหญ่) กับ **ST7789**
ถ้าแฟลชแล้วจอขาว/ดำสนิท ให้เปลี่ยน `DSP_MODEL` เป็น `DSP_ST7789` แล้ว build ใหม่
(บางล็อตรุ่น ST7789 ยังต้องสลับสี/กลับภาพเพิ่ม — ปรับที่ `displayST7789conf.h`)

### 7.2 ทัชกดผิดจุด / แกนกลับด้าน
ค่าคาลิเบรตใน `myoptions.h` (`TS_X_MIN/MAX`, `TS_Y_MIN/MAX`) ใช้ได้กับบอร์ดที่วัดมา
ถ้าทัชเพี้ยน ให้เปิด log ทาง Serial (115200) แล้วใช้คำสั่ง `dbgtouch` ดูค่าดิบที่กด 4 มุม
เอาไปใส่แทนค่าเดิม — ถ้าแกน X/Y สลับกัน ให้สลับคู่ `TS_X_*` กับ `TS_Y_*`

### 7.3 ต่อ Wi-Fi แล้วแต่ไม่มีเสียง
- ต้องกดเล่นสถานีก่อน (หน้าจอ/เว็บ) — ระบบไม่เล่นเองตอนบูต
- เช็คระดับเสียง (`vol+` ทาง telnet หรือปุ่มบนจอ)
- ถ้าลำโพงเงียบสนิททั้งที่เล่นอยู่: บอร์ดบางล็อต (ESP32-32E) มีขา enable แอมป์ ต้องดึง **GPIO4 HIGH**
  — ยังไม่ได้ยืนยันกับบอร์ดนี้ ถ้าต้องลองให้เพิ่มใน `yoRadio.ino` ช่วง `setup()`

### 7.4 ชื่อสถานีภาษาไทยบนจอเป็นตัวประหลาด
ฟอนต์บนจอเป็น ASCII 5×7 ไม่มี glyph ไทย (มีแค่ ASCII + Cyrillic)
ชื่อไทยจะแสดงถูกเฉพาะบน WebUI — ถ้าอยากอ่านบนจอได้ ให้ตั้งชื่อสถานีเป็นอังกฤษใน `playlist.csv`

### 7.5 เสียงรบกวนตอนแตะจอ / ทัชหลุดขณะเล่น
`player.cpp` เปิด DAC **ทั้งสองช่อง** (`I2S_DAC_CHANNEL_BOTH_EN`) = GPIO25 และ GPIO26
แต่ GPIO25 ถูกใช้เป็น SCK ของทัช → ขาสองตัวแย่งกัน
ถ้าเจอปัญหา ให้แก้ `src/core/player.cpp`:
`Audio(true, I2S_DAC_CHANNEL_BOTH_EN)` → `Audio(true, I2S_DAC_CHANNEL_LEFT_EN)` (DAC2 = GPIO26 อย่างเดียว)
**ยังไม่ได้ทดสอบ** — ถ้าทำแล้วเสียงยังออกปกติและทัชนิ่งขึ้น ถือว่าแก้ถูก

### 7.6 `reset` ในหน้า Tools ทำให้เวลาเพี้ยน
ปุ่ม reset คืนค่า timezone เป็น UTC+3 และ NTP เป็น `pool.ntp.org` — ตั้ง +7 ใหม่ทุกครั้ง
(ปุ่ม `format` ล้าง SPIFFS = playlist และไฟล์ `www/` หายหมด)

### 7.7 เสียงซ่า/แตกเป็นช่วง ๆ แล้วหายเอง (อาการที่เจอ แต่ยังไม่สรุปสาเหตุ)

อาการที่สังเกต: ฟังได้ต่อเนื่องนานเป็นปกติ แต่บางช่วงมีเสียงคล้ายสัญญาณรบกวนเข้าลำโพง
แล้วกลับมาปกติเองภายในไม่กี่วินาที — ยังไม่ทราบว่าเกิดจากข้อไหนในนี้

ผู้ต้องสงสัย 3 ข้อ ไล่ทดสอบง่ายไปยาก:

1. **DAC ออกช่อง GPIO25 ที่ชนกับ SCK ทัช** (ข้อ 7.5) — ลองแตะ/กดจอค้างไว้ตอนที่เสียงซ่า
   ถ้าซ่าเฉพาะตอนแตะ = ข้อนี้ หรือทดสอบให้ชัดกว่านั้นโดยถอดสายทัชชั่วคราวแล้วฟัง
2. **Wi-Fi กระตุก/รีบัฟเฟอร์** — สังเกตว่าตรงกับช่วงที่สัญญาณ Wi-Fi อ่อน (RSSI ต่ำบนจอ)
   หรือช่วงที่สถานีส่งแบบ HLS/chunked — upstream แก้เรื่องนี้ใน v0.9.700–v0.9.720
3. **ไฟเลี้ยงไม่นิ่ง** — ถ้าใช้ไฟจากพอร์ต USB ของคอม ให้ลองเปลี่ยนเป็นอะแดปเตอร์ 5V ≥2A
   ถ้าซ่าลดลงชัดเจน = เรื่องไฟ ไม่ใช่โค้ด

วิธีเก็บข้อมูลให้สรุปได้: จด **เวลาที่เกิด + ชื่อสถานี + กำลังแตะจอหรือไม่ + RSSI ตอนนั้น**
ถ้าเกิดซ้ำบ่อยจนชี้เป้าได้ ค่อย build แพตช์ข้อ 7.5 หรืออัปขึ้น v0.9.720 ทีเดียว (ยังไม่ทำตอนนี้)

### 7.8 ไอคอนใต้จอไม่สื่อความหมาย (`♦♠`, `‼§`, `◘`)

`iptxtFmt`, `voltxtFmt` และไอคอน RSSI ของ yoRadio ใช้รหัสอักขระพิเศษ (`\010`, `\023\025`, `\001..\006`)
ซึ่งมีเฉพาะในฟอนต์ `yofont10x14` ที่จอ ILI9225 ใช้ — แต่จอ CYD (ILI9341) ใช้ฟอนต์ ASCII มาตรฐาน
ของ Adafruit ที่**ไม่มี glyph พวกนี้** ตัวอักษรจึงไปออกเป็นอักขระ CP437 แทน:

| ของเดิม | ที่เห็นบนจอ | ความหมายจริง |
|---|---|---|
| `\010` นำหน้า IP | `◘` (กล่องดำ) | ไอคอน IP |
| `\023\025` นำหน้าค่าเสียง | `‼§` (คล้าย `!!$`) | ไอคอนลำโพง |
| `\001..\006` (RSSI) | `♦♠` / `♣` | แท่งสัญญาณ Wi-Fi 4 ระดับ |

แก้แล้วใน fork นี้ด้วย 2 ไฟล์:

- `src/displays/conf/displayILI9341conf_custom.h` (ไฟล์ทับ conf เดิม) → เปลี่ยนเป็น `IP %s`, `VOL %d`
  และย่อ `rssiConf` เป็น textsize 1 เพื่อให้ `WiFi -55` พอดีขอบขวา
- `myoptions.h` → `#define RSSI_DIGIT true` ให้ RSSI แสดงเป็นตัวเลข dBm แทนไอคอน

ผลที่ควรเห็นหลังแฟลช: `IP 192.168.1.146` (ซ้าย) · `VOL 48` (กลาง) · `WiFi -47` (ขวา)
**ยังไม่ได้ทดสอบบนจอจริง** — ถ้าตัวอักษรทับกัน ปรับ `iptxtConf`/`voltxtConf`/`rssiConf` ในไฟล์ custom ได้เลย

---

## 8. ที่ทดสอบแล้ว / ยังไม่ได้ทดสอบ

ทดสอบบนบอร์ดจริงแล้ว (โฟลว์ตามเอกสารนี้):
- จอ ILI9341 แสดงผลถูกต้อง, backlight PWM หรี่ได้
- ทัช XPT2046 ตรงจุดหลังใช้ค่าคาลิเบรตชุดนี้
- เสียงออกลำโพงบนบอร์ดผ่าน DAC ภายใน
- WebUI เปิดได้ ตั้ง Wi-Fi/เวลา/playlist ได้

ยังไม่ได้ทดสอบ:
- พรีบิลด์ใน Releases (สร้างจากซอร์สนี้แต่ยังไม่ได้แฟลชตรวจ)
- พาเนล ST7789 (ข้อ 7.1)
- patch ลด DAC เหลือช่องเดียว (ข้อ 7.5)
- ข้อความ `IP / VOL / WiFi` แทนไอคอน (ข้อ 7.8) — ยังไม่ได้ดูว่าตัวอักษรชนกันหรือไม่บนจอจริง
- บอร์ด CYD รุ่น 3.5"/4.0" — พินคนละชุด ใช้ `myoptions.h` นี้ไม่ได้

---

## 9. อัปเดตตาม upstream

```bash
git remote add upstream https://github.com/e2002/yoradio
git fetch upstream --tags
git rebase v0.9.xxx        # หรือ merge แล้วแก้ myoptions.h ถ้า define เปลี่ยน
```

---

## 10. License / เครดิต

- yoRadio: © e2002 — **GPL-3.0** (ดู `LICENSE`) fork นี้จึงเป็น GPL-3.0 ตามไปด้วย
- `myoptions.h`, `mytheme.h`: Levente Daradici / LazyDays Creation ตามที่ระบุในไฟล์
- บทความ/วิดีโอวิธีทำ CYD: ช่อง Levente Daradici

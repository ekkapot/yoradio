# mbedTLS shim — ใช้เฉพาะ ESP32 core 3.x

ไฟล์ในโฟลเดอร์นี้คัดลอกมาจาก mbedTLS 3.x เพื่อให้ `AsyncWebSocket.cpp` ของ yoRadio คอมไพล์ผ่าน
บน Arduino-ESP32 **core 3.x**

สาเหตุ: `yoRadio/src/AsyncWebServer/AsyncWebSocket.cpp` เรียก
`mbedtls_sha1_starts_ret()` / `mbedtls_sha1_update_ret()` / `mbedtls_sha1_finish_ret()`
ซึ่ง mbedTLS 3 ถอดออกแล้ว (เหลือชื่อใหม่ที่ไม่มี `_ret`) และ `#include "mbedtls/sha1.h"`
แบบเครื่องหมายคำพูดจะหาไฟล์ในโฟลเดอร์ของตัวเองก่อน จึงวางไฟล์ชุดนี้ทับได้เลย

## วิธีใช้

```powershell
Copy-Item .\extras\core3-mbedtls-shim\mbedtls .\yoRadio\src\AsyncWebServer\ -Recurse
```

แล้ว build ตามปกติ

## ข้อควรระวัง

- **core 2.0.14: ห้ามวางไฟล์ชุดนี้** — จะชนกับ mbedTLS 2.28 ที่มากับ core และคอมไพล์ไม่ผ่าน
  (build ที่ทดสอบในเอกสาร `CYD-2.8.md` ใช้ core 2.0.14 แบบไม่มี shim)
- ไฟล์ `compat-2.x.h` และ `sha1.h` เป็นของ The Mbed TLS Contributors
  (Apache-2.0 OR GPL-2.0-or-later) ไม่ใช่โค้ดของ yoRadio

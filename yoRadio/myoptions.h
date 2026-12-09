//Thanks to Levente Daradici for the "myoptions" file and his dedication to
// solving the CYD issues with yoRadio Project.
// His youtube channel: https://www.youtube.com/@LeventeDaradici/videos


#ifndef myoptions_h
#define myoptions_h
 
#define DSP_MODEL           DSP_ILI9341
#define DSP_HSPI            true
#define LED_INVERT          true
#define TFT_CS              15
#define TFT_DC              2
#define TFT_RST             -1
#define LED_BUILTIN         17
#define BRIGHTNESS_PIN      21
#define I2S_INTERNAL            true
#define PLAYER_FORCE_MONO           true
//#define I2S_DOUT            22
//#define I2S_BCLK            16
//#define I2S_LRC             4
#define TS_MODEL            TS_MODEL_XPT2046
#define TS_SPIPINS          25, 39, 32    /* SCK, MISO, MOSI */
#define TS_CS               33
#define TS_X_MIN              450         /*  Touch calibration: raw X min (measured via dbgtouch)  */
#define TS_X_MAX              3820        /*  Touch calibration: raw X max (measured via dbgtouch)  */
#define TS_Y_MIN              620         /*  Touch calibration: raw Y min (measured via dbgtouch)  */
#define TS_Y_MAX              3830        /*  Touch calibration: raw Y max (measured via dbgtouch)  */
//#define IR_PIN              27 // Not used here
//#define LIGHT_SENSOR        34 // Enable it to get automatic brightness control 
#define AUTOBACKLIGHT_MAX   1024
// จอ CYD ใช้ฟอนต์ ASCII ของ Adafruit ซึ่งไม่มีไอคอน RSSI ของ yoRadio
// -> แสดง RSSI เป็นข้อความ "WiFi -55" แทนไอคอนแท่ง
#define RSSI_DIGIT          true
 
#endif

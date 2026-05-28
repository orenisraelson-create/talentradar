# ESP32 GamePad - משחקים קלאסיים על OLED

קוד מלא עובד עם ג'ויסטיק אנלוגי, OLED display וללא זמזם.

## רכיבים נדרשים

- **ESP32** (DevKit או דומה)
- **OLED Display** 128x64 (SSD1306) - I2C, 1.30"
- **Joystick Module** (עם X, Y axes + לחיצה)
- **חוטים וחיישנים**

## חיבורים (Wiring)

```
ESP32 ←→ OLED Display (I2C)
GPIO21 (SDA) ←→ SDA
GPIO22 (SCL) ←→ SCL
GND ←→ GND
3.3V ←→ VCC

Joystick Module:
GPIO35 (JOY_X) ←→ X (Analog)
GPIO34 (JOY_Y) ←→ Y (Analog)
GPIO27 (JOY_SW) ←→ SW (Button)
GND ←→ GND
+5V ←→ +5V (או 3.3V)
```

## התקנה ב-Arduino IDE

1. **שדרגו Arduino IDE** (v2.0+)

2. **הוסיפו את ESP32 Board**
   - File → Preferences
   - Board Manager URLs: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   - Tools → Board Manager → חיפוש "esp32" → Install

3. **בחרו את ה-Board**
   - Tools → Board → ESP32 → "ESP32 Dev Module"

4. **התקינו U8g2 Library**
   - Sketch → Include Library → Manage Libraries
   - חיפוש "U8g2" → Install (של Olikraus)

5. **העתיקו את הקוד**
   - פתחו את `ESP32_GamePad.ino` ב-Arduino IDE

6. **בחרו את ה-Port**
   - Tools → Port → בחרו את ה-COM port של ה-ESP32

7. **Upload!**
   - Sketch → Upload (או Ctrl+U)

## משחקים

### 🐍 SNAKE
- **תפקיד**: אכלו תוך שהימנעו מהתנגשויות
- **בקרה**: 
  - Joystick למעלה/למטה/ימין/שמאל כדי לנוע
  - כל גביעה משפרת מהירות
- **זכייה**: הגדלו את הנקודות ככל שניתן!

### 🔶 BREAKOUT
- **תפקיד**: שברו את כל הלבנים
- **בקרה**:
  - Joystick ימין/שמאל לתנועת המחבט
  - הכדור נע אוטומטית
- **זכייה**: שברו את כל הלבנים!

### 👾 PACMAN
- **תפקיד**: אכלו את כל הנקודות והימנעו מהרוחות
- **בקרה**:
  - Joystick למעלה/למטה/ימין/שמאל
  - שתי רוחות שרודפות אחריכם
- **זכייה**: אכלו את כל הנקודות!

### 🦍 DONKEY KONG
- **תפקיד**: קפצו על הפלטפורמות וימנעו מהחביות
- **בקרה**:
  - Joystick ימין/שמאל להנעת השחקן
  - לחץ על ה-Joystick לקפיצה
- **זכייה**: הימנעו מהחביות!

## כללים

- **חזרה לתפריט**: כאשר המשחק נגמר, לחצו על הג'ויסטיק
- **ניווט**: Joystick למעלה/למטה בתפריט, לחץ להפעלה
- **זוז אוטומטי**: התלחק לא דרוש לרוב

## התאמות אופציונליות

### שינוי ה-pins:
```cpp
#define JOY_X    35    // שנו למספר ה-pin שלכם
#define JOY_Y    34
#define JOY_SW   27
```

### שינוי threshold הג'ויסטיק:
```cpp
int threshold = 700;  // פחות = רגישות יותר
```

### I2C Address (אם צריך):
```cpp
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// אם לא עובד, נסו:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, U8X8_PIN_NONE, 0x3C);
```

## Troubleshooting

**הדיספליי לא מופיע?**
- בדקו את חיבורי SDA/SCL
- נסו שינוי של I2C address (0x3C או 0x3D)

**הג'ויסטיק לא מגיב?**
- בדקו את חיבורי X, Y, SW
- וודא שה-joystick מחובר ל-3.3V (לא 5V בחכם)
- נסו להדפיס ערכים: `Serial.println(analogRead(JOY_X));`

**התחיל לנדנד?**
- הג'ויסטיק צריך כיול - הקוד עושה את זה בעצמו בעת startup

## Pin Reference

| Function | GPIO | Type | Connection |
|----------|------|------|-----------|
| Joystick X | 35 | Analog In | X axis |
| Joystick Y | 34 | Analog In | Y axis |
| Joystick Button | 27 | Digital In | SW |
| OLED SDA | 21 | I2C | Display |
| OLED SCL | 22 | I2C | Display |
| GND | GND | Power | All |
| 3.3V | 3.3V | Power | Display |
| +5V | +5V | Power | Joystick (optional) |

---

**יצירה עם ❤️ לESP32 lovers**

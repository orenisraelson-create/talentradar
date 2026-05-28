# ESP32 GamePad - משחקים קלאסיים על OLED

קוד מלא עובד עם 4 כפתורים, OLED display וזמזם לESP32.

## רכיבים נדרשים

- **ESP32** (DevKit או דומה)
- **OLED Display** 128x64 (SSD1306) - I2C, 1.30"
- **4 כפתורי Push** (UP, DOWN, LEFT, RIGHT)
- **1 Buzzer/זמזם** (piezo)
- **חוטים וחיישנים**

## חיבורים (Wiring)

```
ESP32 ←→ OLED Display (I2C)
GPIO21 (SDA) ←→ SDA
GPIO22 (SCL) ←→ SCL
GND ←→ GND
3.3V ←→ VCC

כפתורים:
GPIO32 ←→ BTN_UP
GPIO33 ←→ BTN_DOWN
GPIO25 ←→ BTN_LEFT
GPIO26 ←→ BTN_RIGHT

Buzzer:
GPIO13 ←→ BUZZER (+)
GND ←→ BUZZER (-)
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
- **תפקיד**: אכלו תוך שהימנעו מהתנגשות
- **בקרה**: 
  - UP/DOWN/LEFT/RIGHT כדי לנוע
  - כל גביעה משפרת מהירות
- **זכייה**: הגדלו את הנקודות ככל שניתן!

### 🔶 BREAKOUT
- **תפקיד**: שברו את כל הלבנים
- **בקרה**:
  - LEFT/RIGHT לתנועת המחבט
  - UP/DOWN מיושנים (עתידיים)
- **זכייה**: שברו את כל הלבנים!

## כללים

- **חזרה לתפריט**: כאשר המשחק נגמר, לחצו כל כפתור
- **דבירונג**: דירוג 150ms בין לחצות כפתורים
- **זוז אוטומטי**: התלחק לא דרוש, הנקה תעשה את עצמה

## התאמות אופציונליות

### שינוי ה-pins:
```cpp
#define BTN_UP    32    // שנו למספר הכפתור שלכם
#define BTN_DOWN  33
#define BTN_LEFT  25
#define BTN_RIGHT 26
#define BUZZER    13
```

### שינוי מהירות המשחק:
```cpp
int snakeSpeed = 90;  // מילישניות, פחות = מהר יותר
```

### I2C Address (אם צריך):
```cpp
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// אם לא עובד, נסו את זה:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, U8X8_PIN_NONE, 0x3C);
```

## Troubleshooting

**הדיספליי לא מופיע?**
- בדקו את חיבורי SDA/SCL
- נסו שינוי של I2C address (0x3C או 0x3D)
- במעקב סדרתי: `Serial.begin(115200); Serial.println("Test");`

**הכפתורים לא עובדים?**
- בדקו את המשיכה פנימית (INPUT_PULLUP)
- וודא GND חיבור נכון
- נסו להדפיס ערכי כפתורים למעקב סדרתי

**הזמזם לא משמע?**
- בדקו את פולריות הזמזם
- וודא GPIO13 פנוי בגרסה שלכם

## הרחבות עתידיות

- [ ] Pac-Man game
- [ ] Flappy Bird
- [ ] High score storage (EEPROM)
- [ ] Menu animations
- [ ] More sound effects

---

**יצירה עם ❤️ לESP32 lovers**

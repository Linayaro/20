<div dir="rtl" align="right">

<h1>בקרת PID של מטוטלת הפוכה - מעבדה 15, קבוצה 20</h1>

<p><strong>הוראות למפעיל (README) | מימוש פיזי: <code>PID_Group20.ino</code></strong></p>

<p>המערכת מבוססת על Arduino Uno ומיישמת בקרת מטוטלת הפוכה בחוג סגור באמצעות מנוע DC, דרייבר ואנקודר. מטרת המערכת היא להביא את המטוטלת לזווית יעד מוגדרת תוך צמצום שגיאת המצב המתמיד. המערכת מאפשרת הזנת פרמטרי בקרה, הפעלת ניסויים ואיסוף נתונים לצורך ניתוח ביצועים.</p>

<h2>1. הכנה, חיבור ואתחול</h2>

<ol dir="rtl" align="right">
  <li>קבעו את ערכת המטוטלת לשולחן באמצעות מלקחיים.</li>
  <li>ודאו שכל הרכיבים מחוברים בהתאם לשרטוט התכן ושהמטוטלת יכולה לנוע ללא הפרעה.</li>
  <li>חברו את Arduino Uno למחשב באמצעות USB ובחרו ב-Arduino IDE את הלוח ואת הפורט המתאימים.</li>
  <li>ודאו שספריית <code>Encoder</code> מותקנת בסביבת הפיתוח וטענו את קובץ הקוד לבקר.</li>
  <li>חברו את ספק המתח של הערכה הפיזית.</li>
  <li>פתחו את <strong>Serial Monitor במהירות 9600 baud</strong> ובחרו בסיומת שורה <code>New Line</code>.</li>
  <li>ודאו שמופיע תפריט הפקודות של המערכת.</li>
</ol>

<p><strong>אזהרת בטיחות:</strong> אין להפעיל את המנוע ללא קיבוע יציב של הערכה לשולחן. אין לגעת במטוטלת בזמן פעולת המנוע.</p>

<h2>2. פקודות המפעיל</h2>

<table dir="rtl">
  <tr>
    <th align="right">פקודה</th>
    <th align="right">תפקיד</th>
  </tr>
  <tr>
    <td><code>ZERO</code></td>
    <td align="right">איפוס ספירת האנקודר במיקום הנוכחי</td>
  </tr>
  <tr>
    <td><code>SET Kp Ki Kd Angle</code></td>
    <td align="right">הגדרת פרמטרי הבקרה וזווית היעד</td>
  </tr>
  <tr>
    <td><code>ANGLE</code></td>
    <td align="right">הצגת הזווית הנוכחית</td>
  </tr>
  <tr>
    <td><code>START</code></td>
    <td align="right">התחלת ניסוי הבקרה</td>
  </tr>
  <tr>
    <td><code>STOP</code></td>
    <td align="right">עצירת הניסוי והמנוע</td>
  </tr>
  <tr>
    <td><code>HELP</code></td>
    <td align="right">הצגת רשימת הפקודות</td>
  </tr>
</table>

<p>יש להזין הגברים שאינם שליליים, כאשר Kp חייב להיות חיובי לצורך התחלת ניסוי. זווית היעד מוגבלת לתחום ±15°.</p>

<h2>3. פרמטרי הבקרה שנבחרו</h2>

<table dir="rtl">
  <tr>
    <th align="right">פרמטר</th>
    <th align="center">בקר P</th>
    <th align="center">בקר PID</th>
  </tr>
  <tr>
    <td align="right">Kp</td>
    <td align="center">10</td>
    <td align="center">8.09</td>
  </tr>
  <tr>
    <td align="right">Ki</td>
    <td align="center">0</td>
    <td align="center">10.11</td>
  </tr>
  <tr>
    <td align="right">Kd</td>
    <td align="center">0</td>
    <td align="center">0.303</td>
  </tr>
  <tr>
    <td align="right">פיצוי חיכוך מרבי (PWM)</td>
    <td align="center">0</td>
    <td align="center">15</td>
  </tr>
</table>

<p>הפרמטרים נבחרו בעקבות תהליך כיול ניסויי בערכה הפיזית.</p>

<h2>4. ביצוע ניסוי באמצעות בקר P</h2>

<ol dir="rtl" align="right">
  <li>הזינו <code>STOP</code>.</li>
  <li>הציבו את המטוטלת במצב האנכי העליון.</li>
  <li>הזינו <code>ZERO</code>.</li>
  <li>הזינו <code>SET 10 0 0 

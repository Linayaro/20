<div dir="rtl" align="right">

# בקרת PID של מטוטלת הפוכה - מעבדה 15, קבוצה 20

**הוראות למפעיל (README) | מימוש פיזי: `PID_Group20.ino`**

המערכת מבוססת על Arduino Uno ומיישמת בקרת מטוטלת הפוכה בחוג סגור באמצעות מנוע DC, דרייבר ואנקודר. מטרת המערכת היא להביא את המטוטלת לזווית יעד מוגדרת תוך צמצום שגיאת המצב המתמיד. המערכת מאפשרת הזנת פרמטרי בקרה, הפעלת ניסויים ואיסוף נתונים לצורך ניתוח ביצועים.

## 1. הכנה, חיבור ואתחול

<ol dir="rtl" align="right">
<li>קבעו את ערכת המטוטלת לשולחן באמצעות מלקחיים.</li>
<li>ודאו שכל רכיבי המערכת מחוברים בהתאם לשרטוט התכן ושהמטוטלת יכולה לנוע ללא הפרעה.</li>
<li>חברו את Arduino Uno למחשב באמצעות USB ובחרו בסביבת Arduino IDE את הלוח ואת הפורט המתאימים.</li>
<li>ודאו שספריית <code>Encoder</code> מותקנת בסביבת הפיתוח וטענו את קובץ הקוד לבקר.</li>
<li>חברו את ספק המתח של הערכה הפיזית.</li>
<li>פתחו את חלון Serial Monitor במהירות <strong>9600 baud</strong> ובחרו בסיומת שורה <code>New Line</code>.</li>
<li>ודאו שמופיע תפריט הפקודות של המערכת.</li>
</ol>

**אזהרת בטיחות:** אין להפעיל את המנוע ללא קיבוע יציב של הערכה לשולחן. אין לגעת במטוטלת בזמן פעולת המנוע.

## 2. פקודות המפעיל

<table dir="rtl" align="right">
<tr><th>פקודה</th><th>תפקיד</th></tr>
<tr><td><code>ZERO</code></td><td>איפוס ספירת האנקודר במיקום הנוכחי</td></tr>
<tr><td><code dir="ltr">SET Kp Ki Kd Angle</code></td><td>הגדרת פרמטרי הבקרה וזווית היעד</td></tr>
<tr><td><code>ANGLE</code></td><td>הצגת הזווית הנוכחית</td></tr>
<tr><td><code>START</code></td><td>התחלת ניסוי הבקרה</td></tr>
<tr><td><code>STOP</code></td><td>עצירת הניסוי והמנוע</td></tr>
<tr><td><code>HELP</code></td><td>הצגת רשימת הפקודות</td></tr>
</table>

יש להזין הגברים שאינם שליליים, כאשר Kp חייב להיות חיובי לצורך התחלת ניסוי. זווית היעד מוגבלת לתחום ±15°.

## 3. פרמטרי הבקרה שנבחרו

<table dir="rtl" align="right">
<tr><th>פרמטר</th><th>בקר P</th><th>בקר PID</th></tr>
<tr><td>Kp</td><td>10</td><td>8.09</td></tr>
<tr><td>Ki</td><td>0</td><td>10.11</td></tr>
<tr><td>Kd</td><td>0</td><td>0.303</td></tr>
<tr><td>פיצוי חיכוך מרבי (PWM)</td><td>0</td><td>15</td></tr>
</table>

הפרמטרים נבחרו בעקבות תהליך כיול ניסויי בערכה הפיזית.

## 4. ביצוע ניסוי באמצעות בקר P

<ol dir="rtl" align="right">
<li>הזינו <code>STOP</code>.</li>
<li>הציבו את המטוטלת במצב האנכי העליון.</li>
<li>הזינו <code>ZERO</code>.</li>
<li>הזינו <code dir="ltr">SET 10 0 0 3</code>.</li>
<li>הסיטו את המטוטלת לזווית התחלתית בתחום ±45° ביחס לאפס.</li>
<li>הזינו <code>ANGLE</code> ובדקו את הזווית ההתחלתית.</li>
<li>הרחיקו את הידיים מאזור התנועה והזינו <code>START</code>.</li>
<li>עקבו אחר נתוני המדידה המופיעים בחלון Serial Monitor.</li>
<li>בסיום הניסוי הזינו <code>STOP</code>.</li>
</ol>

## 5. ביצוע ניסוי באמצעות בקר PID

<ol dir="rtl" align="right">
<li>הזינו <code>STOP</code>.</li>
<li>הציבו את המטוטלת במצב האנכי העליון.</li>
<li>הזינו <code>ZERO</code>.</li>
<li>הזינו <code dir="ltr">SET 8.09 10.11 0.303 3</code>.</li>
<li>הסיטו את המטוטלת לזווית התחלתית בתחום ±45° ביחס לאפס.</li>
<li>הזינו <code>ANGLE</code> ובדקו את הזווית ההתחלתית.</li>
<li>הרחיקו את הידיים מאזור התנועה והזינו <code>START</code>.</li>
<li>עקבו אחר נתוני המדידה המופיעים בחלון Serial Monitor.</li>
<li>בסיום הניסוי הזינו <code>STOP</code>.</li>
</ol>

בשני הניסויים זווית היעד היא 3°, בהתאם לניסויים המוצגים בדוח.

## 6. איסוף נתונים וניתוח ביצועים

במהלך הניסוי מודפסים נתונים בפורמט CSV במרווחים של כ-40 מילישניות.

<table dir="rtl" align="right">
<tr><th>משתנה</th><th>משמעות</th></tr>
<tr><td>Time</td><td>זמן מתחילת הניסוי בשניות</td></tr>
<tr><td>Desired</td><td>זווית היעד במעלות</td></tr>
<tr><td>Angle</td><td>הזווית הנמדדת במעלות</td></tr>
<tr><td>Error</td><td>ההפרש בין זווית היעד לזווית הנמדדת</td></tr>
<tr><td>PWM</td><td>אות הפעלה חתום בתחום ±170</td></tr>
</table>

ניתן להעתיק את הנתונים לצורך הפקת גרפים וחישוב זמן העלייה, תגובת היתר ושגיאת המצב המתמיד.

## 7. מנגנוני בטיחות

<ul dir="rtl" align="right">
<li>התחלת ניסוי מותנית באיפוס האנקודר ובהגדרת פרמטרי בקרה תקינים.</li>
<li>הזווית ההתחלתית מוגבלת לתחום ±45°.</li>
<li>המנוע נעצר אוטומטית בחריגה מזווית של ±60°.</li>
<li>משך הניסוי מוגבל ל-8 שניות.</li>
<li>מתח הבקרה הנומינלי מוגבל לתחום ±6V.</li>
<li>שינוי פרמטרי הבקרה אינו אפשרי בזמן ניסוי פעיל.</li>
<li>ניתן לעצור את הניסוי באמצעות הפקודה <code>STOP</code>.</li>
</ul>

מנגנוני הבטיחות בתוכנה אינם תחליף לקיבוע הערכה ולהרחקת הידיים מאזור התנועה.

## 8. תקלות נפוצות

<table dir="rtl" align="right">
<tr><th>הודעה או מצב</th><th>פעולה נדרשת</th></tr>
<tr><td dir="ltr"><code>ERROR: Send ZERO first.</code></td><td>הציבו את המטוטלת במצב האנכי העליון והזינו ZERO.</td></tr>
<tr><td dir="ltr"><code>ERROR: Set PID parameters first.</code></td><td>הגדירו פרמטרי בקרה תקינים באמצעות SET.</td></tr>
<tr><td dir="ltr"><code>ERROR: Invalid parameters.</code></td><td>בדקו את מספר הפרמטרים ואת תקינות הקלט.</td></tr>
<tr><td dir="ltr"><code>ERROR: Parameters out of range.</code></td><td>בדקו את ערכי ההגברים ואת זווית היעד.</td></tr>
<tr><td dir="ltr"><code>ERROR: Initial angle too large.</code></td><td>החזירו את המטוטלת לטווח הזוויות ההתחלתיות המותר.</td></tr>
<tr><td dir="ltr"><code>Send STOP first.</code></td><td>עצרו את הניסוי לפני הזנת פקודה נוספת.</td></tr>
<tr><td dir="ltr"><code>SAFETY STOP: Angle limit exceeded.</code></td><td>המערכת נעצרה עקב חריגה ממגבלת הזווית.</td></tr>
<tr><td dir="ltr"><code>SAFETY STOP: Time limit reached.</code></td><td>המערכת נעצרה בתום זמן הניסוי המרבי.</td></tr>
<tr><td>המטוטלת אינה נעה</td><td>בדקו את חיבורי החומרה, ספק המתח ופרמטרי הבקרה.</td></tr>
</table>

במקרה של תנועה בלתי צפויה יש לעצור את הניסוי ולנתק את ספק המתח לפני בדיקת החומרה.

## 9. סימולציה בסביבת Tinkercad

במסגרת העבודה נבנה מעגל בסביבת Tinkercad לצורך המחשת תכן המערכת. בסימולטור נעשה שימוש בדרייבר L293D כתחליף פונקציונלי לדרייבר L298N שבערכה הפיזית.

במהלך הבדיקות התקבל משוב מהאנקודר, אך המנוע המשולב באנקודר לא חזר לפעול לאחר עצירתו. בעקבות מגבלה זו, אימות פעולת הבקרה בחוג סגור, כיול הפרמטרים ואיסוף נתוני הניסויים בוצעו באמצעות הערכה הפיזית.

**קישור לסימולציה:** [המערכת ב-Tinkercad](https://www.tinkercad.com/things/5inDLikCHqN/editel?returnTo=%2Fdashboard%3Futm_source%3Dchatgpt.com&sharecode=drcv7zElZT6ecj9iMfr3Lphml2VDBzvqn0ZPNeo4wLU)

## 10. סיום העבודה

<ol dir="rtl" align="right">
<li>הזינו <code>STOP</code>.</li>
<li>ודאו שהמנוע אינו מופעל.</li>
<li>שמרו את נתוני הניסוי במידת הצורך.</li>
<li>נתקו את ספק המתח ואת חיבור ה-USB.</li>
</ol>

## 11. Project Files

<ul dir="rtl" align="right">
<li><a href="https://github.com/Linayaro/20/blob/main/A02/PID_GROUP_20.pdf">Final Report (PDF)</a></li>
<li><a href="https://github.com/Linayaro/20/blob/main/A02/PID_Group20/PID_Group20.ino">Arduino Source Code</a></li>
<li><a href="https://www.tinkercad.com/things/5inDLikCHqN/editel?returnTo=%2Fdashboard%3Futm_source%3Dchatgpt.com&sharecode=drcv7zElZT6ecj9iMfr3Lphml2VDBzvqn0ZPNeo4wLU">Tinkercad Simulation</a></li>
</ul>

## חברי הקבוצה

<ul dir="rtl" align="right">
<li>לינה יארובינסקי - Lina Yarovinsky</li>
<li>שחר מזרחי - Shahar Mizrachi</li>
<li>ויקטוריה שמיין - Victoria Shmain</li>
</ul>

</div>

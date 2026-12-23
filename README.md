<h1 align="center" dir="rtl">המסע לטירה הקסומה</h1>
<p align="center"><strong>The Journey to the Magical Castle</strong></p>
<p align="center" dir="rtl">משחק תפקידים טקסטואלי לשחקן יחיד, פרויקט קורס בתכנות מונחה עצמים ב־<code dir="ltr">C++20</code></p>
<p align="center" dir="rtl">
  <a href="#story">הסיפור</a> · <a href="#class-diagram">תרשים המחלקות</a> · <a href="#gameplay">חוקי המשחק</a> · <a href="#design">תכנון המחלקות</a> · <a href="#course">דרישות הקורס</a> · <a href="#run">הרצה ובדיקות</a>
</p>

<a name="story"></a>
<h2 dir="rtl">הסיפור</h2>

<p dir="rtl">נסיכת הממלכה כושפה בידי הקוסם האפל ושקעה בתרדמה עמוקה. לפני צאתו לדרך, המלך מעניק לאביר הטוב (הגיבור) את אבן התחייה – חפץ קסום המגן עליו מפני תבוסה מוחלטת. חמוש בציוד בסיסי ובכישור אלמנטלי אחד שבחר בתחילת המשחק, האביר יוצא למסע אל הטירה הקסומה במטרה למצוא את הנזיר היודע הכל ולהשיג ממנו את השיקוי שבעזרתו ניתן להסיר את הכישוף ולהעיר את הנסיכה.</p>

<h3 dir="rtl">תחנה ראשונה – היער האפל</h3>

<p dir="rtl">האביר מתחיל את מסעו במעמקי היער האפל בחיפוש אחר הנזיר היודע הכל, בתקווה שיכוון אותו להמשך הדרך. ביער הוא נתקל במפלצת הראשונה – עכבר יערות מצוי – ונאלץ להילחם בו. לאחר ניצחונו, האביר צובר ניסיון ושלל, ויש לו סיכוי של 50% לפגוש את ניצוץ הגחלילית. אם יבחר לצרף אותה, היא תהפוך לחיה המלווה שלו ותסייע לו בקרבות הבאים. מיד לאחר מכן מופיע הנזיר היודע הכל ומראה לו את הדרך אל גבעות האור.</p>

<h3 dir="rtl">תחנה שנייה – גבעות האור</h3>

<p dir="rtl">האביר מגיע אל גבעות האור, שם הוא נתקל באבירי ארמון האדמה ונאלץ להילחם בשלושה אבירים בקרב אחד. לאחר שהאביר מביס אותם, הוא פוגש את גנרל אבירי האדמה, שמציע לשחקן בחירה אסטרטגית.</p>

<ul dir="rtl">
<li>להילחם בגנרל (קרב רשות) — ניצחון בקרב מול הגנרל פותח קיצור דרך אל הטירה הקסומה ומחליש את הבוס הסופי (המפלצת בטירה תתחיל את הקרב עם פחות נקודות חיים).</li>
<li>לוותר על הקרב — האביר ממשיך בדרך הארוכה אל הטירה הקסומה, והבוס הסופי בטירה יישאר חזק יותר ועם כמות חיים מלאה.</li>
</ul>

<h3 dir="rtl">תחנה שלישית – הטירה הקסומה</h3>

<details dir="rtl">
<summary>פתיחת פרטי הקרב האחרון וסיום העלילה</summary>
<p dir="rtl">האביר מגיע אל שערי הטירה הקסומה וקורא &quot;איפה הנזיר?&quot;. בתגובה, הנזיר מופיע מתוך ענן עשן, פורץ בצחוק מרושע ומכריז בדרמטיות מוגזמת &quot;מוהאהאהא! איזה תמים! &#x27;הנזיר היודע הכל&#x27; היה רק תחפושת – אני הוא הקוסם האפל שכישף את הנסיכה כל הזמן הזה, והובלתי אותך ישר אל סופך!&quot;. כאן פורץ הקרב האחרון והמכריע (כאשר כמות החיים של הקוסם האפל נקבעת לפי הבחירה מול הגנרל בגבעות האור). עם תבוסתו של הקוסם האפל, האביר משיג את השיקוי המיוחל, מסיר את הכישוף ומעיר את הנסיכה.</p>
<p dir="rtl">ניצחון על הקוסם האפל מעניק את שיקוי הסרת הכישוף ומסיים את העלילה בהצלת הנסיכה. תבוסה בקרב מפעילה את אבן התחייה ואינה מסיימת את המשחק. אפשר לסיים ביוזמת המשתמש באמצעות בחירה 0 בתפריט.</p>
</details>

<p dir="rtl">ההרפתקה עוברת בשלושה אזורים. אבירי האדמה מיוצגים באמצעות <code dir="ltr">Monster</code>. המלך והנסיכה הם דמויות רקע בעלילה.</p>

<a name="class-diagram"></a>
<h2 dir="rtl">תרשים המחלקות הסופי</h2>

<p dir="rtl">התרשים המאוחד מציג את כל 11 המחלקות, את הירושות ואת קשרי הבעלות וההפניה ביניהן.</p>

[![תרשים המחלקות הסופי של המסע לטירה הקסומה, כולל 11 מחלקות וקשרי ירושה, בעלות והפניה](docs/class-diagram.png)](docs/class-diagram.png)

<p align="center" dir="rtl"><a href="docs/class-diagram.png">פתיחת התרשים בגודל מלא</a></p>

<p dir="rtl">משולש חלול מצביע למחלקת הבסיס. מעוין מלא מסמן בעלות, ובצדו מופיע הבעלים. קו מקווקו מסמן הפניה ללא בעלות. המספרים מציינים ריבוי. הסימון <code dir="ltr">= 0</code> מציין מתודה אבסטרקטית.</p>

<p dir="rtl">החיה עוברת מבעלות <code dir="ltr">World</code> לבעלות <code dir="ltr">Human</code> בעת הצירוף, לעולם לא לשניהם יחד. הקשר מ־<code dir="ltr">LootTable</code> ל־<code dir="ltr">Item</code> מתייחס לחרבות ולשיקויים שנותרו במאגר. לגיבור יש חרב אחת לאחר האתחול ועד שישה שיקויים בתיק.</p>

<p dir="rtl">מינוס הוא שדה פרטי, פלוס הוא פעולה ציבורית וסולמית היא פעולה מוגנת. שדות שירשו מהבסיס, בנאים, מפרקים ופעולות העתקה אינם מוצגים בתרשים.</p>

<a name="gameplay"></a>
<h2 dir="rtl">חוקי המשחק</h2>

<h3 dir="rtl">נתוני האויבים</h3>

<table dir="rtl">
<thead>
<tr><th scope="col">אזור ואויב</th><th scope="col">חיים בתחילת הקרב</th><th scope="col">נזק בהתקפה</th><th scope="col">חולשה</th><th scope="col">ניסיון</th></tr>
</thead>
<tbody>
<tr><td>היער האפל, עכבר יערות</td><td>4 עד 10</td><td>1 עד 3</td><td>רוח</td><td>20</td></tr>
<tr><td>גבעות האור, שלושה אבירי אדמה</td><td>10 עד 21 לכל אביר</td><td>2 עד 4 לכל אביר</td><td>מים</td><td>30 לכל אביר</td></tr>
<tr><td>גבעות האור, הגנרל</td><td>18 עד 24</td><td>3 עד 5</td><td>מים</td><td>40</td></tr>
<tr><td>הטירה הקסומה, הקוסם האפל</td><td>21 עד 30</td><td>4 עד 6</td><td>אור</td><td>50</td></tr>
</tbody>
</table>

<h3 dir="rtl">מהלך תור</h3>

<p dir="rtl">השחקן בוחר אויב חי ותקיפה רגילה או כישור קסם. תקיפה רגילה גורמת ל־3 נזק ועוד תוספת החרב, אם החרב שמישה. כל תקיפה רגילה שוחקת נקודת עמידות אחת בחרב. כישור קסם גורם ל־6 נזק, עולה 3 נקודות קסם ומקבל תוספת של 3 נזק אם האלמנט שלו מתאים לחולשת האויב. כישור קסם אינו שוחק את החרב.</p>

<p dir="rtl">אחרי פעולה תקינה, כל אויב שנותר חי תוקף פעם אחת. אויב שנהרג אינו תוקף בחזרה. בקרב האבירים השחקן בוחר בכל תור איזה אביר לתקוף. עם ירידת חיי הגיבור ל־0 מפסיקים מיד את התקפות האויבים ומפעילים תחייה.</p>

<p dir="rtl">כל פגיעה מורידה מחיי הגיבור את מלוא נזק ההתקפה, בלי לרדת מתחת ל־0 חיים. חרב שעמידותה 0 נשארת מצוידת אך אינה מעניקה תוספת נזק עד להחלפתה.</p>

<h3 dir="rtl">שיקויים וחיה מלווה</h3>

<p dir="rtl">שתיית שיקוי בקרב צורכת תור ואחריה האויבים החיים תוקפים. אם המד המתאים כבר מלא, השיקוי אינו נצרך ולא מתקדם תור. בקשת סיוע מניצוץ אינה צורכת תור ומוסיפה 3 נזק לתקיפה התקינה הבאה, רגילה או קסומה. הסיוע זמין פעם אחת בכל קרב ואינו נצבר.</p>

<p dir="rtl">בחירה לא תקינה, תקיפת אויב מת, כישור ללא מספיק קסם או פעולה שאינה זמינה אינן משנות את מצב המשחק ואינן מקדמות תור. הודעת שגיאה ברורה מסבירה מה יש לתקן.</p>

<h3 dir="rtl">מצב התחלתי</h3>

<p dir="rtl">הגיבור מתחיל ברמה 1, עם 30 חיים מתוך 30, 10 נקודות קסם מתוך 10 ו־0 ניסיון. השחקן בוחר שם ואחד משלושה אלמנטים — רוח, מים או אור. הכישור נשמר כאובייקט <code dir="ltr">Skill</code> בתוך <code dir="ltr">Human</code>.</p>

<p dir="rtl">לגיבור מוקצית חרב אחת. החרב ההתחלתית מוסיפה 5 נזק ועמידותה 5. הוא מתחיל עם שני שיקויים, אחד המחזיר 12 חיים ואחד המחזיר 6 נקודות קסם. כל שיקוי הוא חד־פעמי. בתיק נשמרים שיקויים בלבד, עד שישה. אין בו חרבות חלופיות.</p>

<p dir="rtl">בתחילת משחק <code dir="ltr">World</code> מאתחלת את הגיבור, האויבים וטבלת השלל. התחלה מחדש משחררת את משאבי המשחק הקודם ומאפסת את ההתקדמות.</p>

<h3 dir="rtl">ניסיון ועליית רמה</h3>

<p dir="rtl">ניסיון הגיבור ופרס הניסיון של מפלצת נשמרים כערכי <code dir="ltr">int</code>. כל מפלצת מזכה בניסיון פעם אחת עם המעבר מחיים חיוביים ל־0. כל 50 ניסיון מעלים רמה ומופחתים מהיתרה, גם אם נצבר מספיק ניסיון לכמה רמות. בעליית רמה החיים והקסם מתמלאים עד לתקרות הקבועות 30 ו־10. הרמה פותחת אפשרות לקבל ציוד מתקדם.</p>

<h3 dir="rtl">פתיחת האזורים</h3>

<p dir="rtl">הניצחון על עכבר היערות פותח את גבעות האור. ניצחון על שלושת האבירים באותו מפגש פותח את הטירה ואת האפשרות להילחם בגנרל. קרב הגנרל הוא רשות, והוא זמין לפני הכניסה הראשונה לטירה. ניצחון בו מפחית 8 מחיי הפתיחה של הקוסם האפל. ההפחתה נשמרת גם לאחר תחייה ואינה מצטברת. הכניסה לטירה ללא ניצחון על הגנרל מקבעת את המסלול הארוך.</p>

<h3 dir="rtl">אבן התחייה</h3>

<p dir="rtl">כאשר חיי הגיבור מגיעים ל־0, <code dir="ltr">World</code> מסיימת את המפגש ומחזירה אותו לתחילת האזור הנוכחי. אותו אובייקט <code dir="ltr">Human</code> מקבל שוב חיים וקסם מלאים.</p>

<p dir="rtl">הניסיון, הרמה, הציוד, מצב העמידות, השיקויים שנותרו, החיה שצורפה והאזורים שנפתחו נשמרים. שיקויים שנצרכו אינם חוזרים וטבלת השלל אינה מתמלאת מחדש. האויבים במפגש שלא הושלם נוצרים מחדש עם נתוני פתיחה חדשים. ניסיון ושלל שכבר התקבלו נשמרים, ובניסיון קרב נוסף כל אויב חדש יכול לזכות שוב בפרס פעם אחת.</p>

<p dir="rtl">ניצחון על הקוסם האפל מעניק תמיד את שיקוי הסרת הכישוף ומסיים את העלילה. זהו חפץ עלילתי, הוא אינו תלוי בטבלת השלל או במקום פנוי בתיק.</p>

<a name="loot"></a>
<h2 dir="rtl">שלל וצירוף החיה המלווה</h2>

<h3 dir="rtl">טבלת שלל משותפת בעולם</h3>

<p dir="rtl"><code dir="ltr">World</code> מכילה אובייקט <code dir="ltr">LootTable</code> יחיד. בתחילת משחק חדש נוצר בו מאגר סופי של 12 פריטים: שש חרבות ושישה שיקויים, לפי הטבלה הבאה. הפריטים נשמרים במערך דינמי דרך <code dir="ltr">Item*</code>, כך שמופיעים בו בפועל אובייקטים מסוג <code dir="ltr">Sword</code> ומסוג <code dir="ltr">Potion</code>.</p>

<table dir="rtl">
<thead>
<tr><th scope="col">פריט</th><th scope="col">כמות במאגר</th><th scope="col">תכונה</th><th scope="col">רמת מינימום</th></tr>
</thead>
<tbody>
<tr><td>חרב בסיסית</td><td>3</td><td>תוספת נזק 6</td><td>1</td></tr>
<tr><td>חרב מתקדמת</td><td>3</td><td>תוספת נזק 7</td><td>2</td></tr>
<tr><td>שיקוי חיים</td><td>3</td><td>שחזור 12 חיים</td><td>1</td></tr>
<tr><td>שיקוי קסם</td><td>3</td><td>שחזור 6 נקודות קסם</td><td>1</td></tr>
</tbody>
</table>

<p dir="rtl">עמידות כל חרב שנוצרת היא 5. כל שיקוי הוא חד־פעמי, עמידותו 1 והוא נצרך בשתייה. רמת המינימום נבדקת לפני ההגרלה. הפרס נבחר באופן אקראי ואחיד מתוך הפריטים שנותרו ומתאימים לרמת הגיבור לאחר קבלת הניסיון. פריטים שטרם מתאימים לרמתו נשארים בטבלה. גם <code dir="ltr">Human::receiveReward</code> בודקת את הרמה ודוחה ומשחררת פריט שאינו מתאים, בלי לשנות את הציוד או התיק.</p>

<p dir="rtl">כאשר מפלצת מתה, <code dir="ltr">World</code> מעניקה ניסיון ומבקשת פריט אחד מ־<code dir="ltr">LootTable</code>. הפריט מוסר מהמערך והבעלות עליו מועברת לגיבור. לא נוצרת העתקה של הפרס והוא אינו חוזר לטבלה. אם אין פריט מתאים או שהמאגר התרוקן, הקרב ממשיך כרגיל עם ניסיון בלבד. למפלצת אין מאגר שלל או קשר ל־<code dir="ltr">LootTable</code>.</p>

<h3 dir="rtl">חרב מצוידת ושיקויים</h3>

<p dir="rtl"><code dir="ltr">Human</code> מחזיקה תמיד חרב אחת באמצעות מצביע בבעלותה, מרגע שיצירת הגיבור הושלמה. חרב חדשה מחליפה אוטומטית את הנוכחית אם היא חזקה יותר, אם הנוכחית שבורה, או אם כוחן זהה ולחדשה עמידות גבוהה יותר. בהחלפה משחררים את החרב הישנה. אחרת הפרס החדש נזרק וזכרונו משתחרר.</p>

<p dir="rtl">פרס מסוג <code dir="ltr">Potion</code> נוסף לתיק אם יש בו מקום. אם התיק מלא, מוצגת הודעה והשיקוי החדש נזרק וזכרונו משתחרר. פרס שהוגרל אינו חוזר לטבלת השלל. אין חרבות חלופיות בתיק. קבלת פרס או החלפת חרב אינן צורכות תור נוסף.</p>

<h3 dir="rtl">ניצוץ הגחלילית</h3>

<p dir="rtl">רק בניצחון הראשון ביער נערכת הגרלה בהסתברות 50% להופעת ניצוץ. אם הופיעה, <code dir="ltr">World</code> יוצרת <code dir="ltr">Pet</code> ושומרת עליה באמצעות <code dir="ltr">wildPet</code>. השחקן יכול לבחור לפגוש אותה ולצרף אותה. אם טרם צורפה היא ממתינה ביער, ואין הגרלה חוזרת בעקבות תחייה.</p>

<p dir="rtl">הפעולה עוברת דרך <code dir="ltr">Interactable::interact</code> אל <code dir="ltr">World::recruitPet</code>. העולם מאמת שהחיה היא <code dir="ltr">wildPet</code> שבבעלותו ושהמפגש מותר. רק <code dir="ltr">World</code> מורשית לקרוא לפעולה הפרטית <code dir="ltr">Human::adoptPet(Pet&amp;)</code>, באמצעות <code dir="ltr">friend class World</code>. הפעולה מקבלת חיה קיימת ומעבירה את הבעלות עליה לגיבור, והעולם מאפס את <code dir="ltr">wildPet</code>. השדה <code dir="ltr">Human::pet</code> נשאר מצביע אופציונלי וערכו <code dir="ltr">nullptr</code> כשאין חיה. החיה נשמרת גם בתחייה ויש לה בעלים אחד בלבד.</p>

<p dir="rtl">בתחילת כל קרב מאפסים את מצב הסיוע של החיה. בקשה חוזרת באותו קרב נדחית. סיוע ממתין שלא נוצל מתבטל בסיום הקרב, גם במקרה של תחייה.</p>

<a name="design"></a>
<h2 dir="rtl">תכנון המחלקות</h2>

<p dir="rtl">התכנון כולל 11 מחלקות. שדות הנתונים מוסתרים וכל מחלקה אחראית לנתונים שלה. <code dir="ltr">World</code> מתאמת בין האובייקטים. <code dir="ltr">RewardOutcome</code> הוא <code dir="ltr">enum</code> פנימי של <code dir="ltr">World</code> לתוצאת פרס ואינו מחלקה נוספת. <code dir="ltr">GameUtils.h</code> מכיל פונקציות עזר משותפות בלבד, ולכן אינו מוסיף מחלקה לתרשים.</p>

<table dir="rtl">
<thead>
<tr><th scope="col">מחלקה</th><th scope="col">תפקיד ונתונים מרכזיים</th></tr>
</thead>
<tbody>
<tr><td><code dir="ltr">World</code></td><td>המחלקה המנהלת. בעלת הגיבור, המפלצות והחיה שטרם צורפה. מכילה <code dir="ltr">LootTable</code> בערך. מנהלת אזורים, קרב, פרסים ותחייה, ומחזירה תוצאות פעולה לתפריט בלי להציג הודעות בעצמה.</td></tr>
<tr><td><code dir="ltr">Character</code></td><td>בסיס אבסטרקטי לגיבור ולאויבים. חיים, תקרת חיים ורמה. מגדירה התקפה והדפסה פולימורפיות וטיפול בנזק.</td></tr>
<tr><td><code dir="ltr">Interactable</code></td><td>בסיס אבסטרקטי למפגש בעולם. מכילה <code dir="ltr">World&amp;</code> שאינו בעלים, ומגדירה <code dir="ltr">interact</code>. מציעה <code dir="ltr">getWorld</code> בגישה מוגנת למחלקות היורשות.</td></tr>
<tr><td><code dir="ltr">Human</code></td><td>יורשת <code dir="ltr">Character</code>. שם, ניסיון שלם, קסם, <code dir="ltr">Skill</code> בערך, חרב בבעלות, חיה אופציונלית ומערך שיקויים. בודקת רמת פרסים. צירוף חיה הוא פעולה פרטית בשליטת <code dir="ltr">World</code> בלבד.</td></tr>
<tr><td><code dir="ltr">Monster</code></td><td>יורשת <code dir="ltr">Character</code> וגם <code dir="ltr">Interactable</code>. סוג אויב, נזק, חולשה ופרס ניסיון. <code dir="ltr">interact</code> מבקשת מ־<code dir="ltr">World</code> לפתוח את הקרב המתאים. אין בבעלותה פריטי שלל.</td></tr>
<tr><td><code dir="ltr">Pet</code></td><td>יורשת <code dir="ltr">Interactable</code>. מייצגת את ניצוץ, עם תוספת נזק ומצב הסיוע בקרב. <code dir="ltr">interact</code> מבקשת מהעולם לצרפה לגיבור.</td></tr>
<tr><td><code dir="ltr">Skill</code></td><td>כישור קסם בעל אלמנט, נזק ועלות קסם. מחשבת נזק לפי חולשת האויב. שימוש בהכלה בתוך <code dir="ltr">Human</code>, כי הכישור הוא יכולת של הגיבור.</td></tr>
<tr><td><code dir="ltr">LootTable</code></td><td>בעלת המערך הדינמי של פריטי הפרס שטרם חולקו. יוצרת את המאגר, בוחרת פריט מתאים ומוציאה אותו תוך העברת בעלות.</td></tr>
<tr><td><code dir="ltr">Item</code></td><td>בסיס אבסטרקטי לפריטים. רמת מינימום ועמידות, זיהוי סוג, שכפול פולימורפי והדפסה.</td></tr>
<tr><td><code dir="ltr">Sword</code></td><td>יורשת <code dir="ltr">Item</code>. שומרת תוספת נזק ומממשת את חוזה הפריט.</td></tr>
<tr><td><code dir="ltr">Potion</code></td><td>יורשת <code dir="ltr">Item</code>. שומרת סוג השפעה וכמות לשחזור. נצרכת פעם אחת ומממשת את חוזה הפריט.</td></tr>
</tbody>
</table>

<h3 dir="rtl">ירושה ופולימורפיזם</h3>

<p dir="rtl">יש שישה קשרי ירושה. <code dir="ltr">Human</code> ו־<code dir="ltr">Monster</code> יורשות מ־<code dir="ltr">Character</code>. <code dir="ltr">Monster</code> ו־<code dir="ltr">Pet</code> יורשות מ־<code dir="ltr">Interactable</code>. <code dir="ltr">Sword</code> ו־<code dir="ltr">Potion</code> יורשות מ־<code dir="ltr">Item</code>. כל הירושות ציבוריות. <code dir="ltr">Monster</code> מדגימה ירושה מרובה שימושית משום שהיא גם דמות שנלחמת וגם ישות שאפשר לפגוש בעולם. אין בסיס משותף לשני ענפי הירושה ולכן אין צורך בירושה וירטואלית.</p>

<p dir="rtl">שלוש מחלקות הבסיס הבאות הן אבסטרקטיות. הסימון <code dir="ltr">= 0</code> בחתימות מציין מתודה וירטואלית טהורה שאין לה מימוש ברירת מחדל. אין ליצור ישירות אובייקט של מחלקת בסיס אבסטרקטית.</p>

<table dir="rtl">
<thead>
<tr><th scope="col">מחלקת בסיס</th><th scope="col">הצהרות וירטואליות טהורות</th><th scope="col">מימוש במחלקות היורשות</th></tr>
</thead>
<tbody>
<tr><td><code dir="ltr">Character</code></td><td><code dir="ltr">virtual int getAttackDamage() const = 0</code><br><code dir="ltr">virtual void write(std::ostream&amp; out) const = 0</code></td><td><code dir="ltr">Human, Monster</code></td></tr>
<tr><td><code dir="ltr">Interactable</code></td><td><code dir="ltr">virtual void interact(Human&amp; hero) = 0</code></td><td><code dir="ltr">Monster, Pet</code></td></tr>
<tr><td><code dir="ltr">Item</code></td><td><code dir="ltr">virtual Kind getKind() const = 0</code><br><code dir="ltr">virtual Item* clone() const = 0</code><br><code dir="ltr">virtual void write(std::ostream&amp; out) const = 0</code></td><td><code dir="ltr">Sword, Potion</code></td></tr>
</tbody>
</table>

<p dir="rtl">בקובצי הכותרת משתמשים ב־<code dir="ltr">override</code> בכל מימוש של החוזה. <code dir="ltr">getKind</code> מחזירה את סוג הפריט: חרב או שיקוי. <code dir="ltr">clone</code> מחזירה עותק חדש מהסוג האמיתי של הפריט, ונחוצה להעתקה עמוקה של <code dir="ltr">LootTable</code>. חלוקת שלל מעבירה את הפריט המקורי ואינה משתמשת ב־<code dir="ltr">clone</code>.</p>

<h3 dir="rtl">קריאות פולימורפיות בפועל</h3>

<p dir="rtl"><code dir="ltr">World</code> מפעילה <code dir="ltr">interact</code> דרך <code dir="ltr">Interactable&amp;</code>, בין אם נבחרה מפלצת ובין אם נבחרה חיה. המימוש במפלצת מפנה ל־<code dir="ltr">World::startBattle</code> והמימוש בחיה מפנה ל־<code dir="ltr">World::recruitPet</code>. הפעולות מבקשות שירות מהעולם, והעולם נשאר אחראי לאימות הפעולה ולניהול המצב.</p>

<p dir="rtl">חישוב התקפה והדפסה דרך <code dir="ltr">Character&amp;</code> מגיעים למימוש המתאים ב־<code dir="ltr">Human</code> או ב־<code dir="ltr">Monster</code>. <code dir="ltr">getKind</code> מזהה את סוג הפרס, <code dir="ltr">write</code> מציגה את פרטי הפריט ו־<code dir="ltr">clone</code> משמשת להעתקה עמוקה של <code dir="ltr">LootTable</code>.</p>

<h3 dir="rtl">הצהרות משלימות</h3>

<p dir="rtl">ל־<code dir="ltr">Character</code>, ל־<code dir="ltr">Interactable</code> ול־<code dir="ltr">Item</code> יש מפרק וירטואלי. שחרור דרך מצביע לבסיס מפעיל את שרשרת המפרקים המתאימה. מפרק <code dir="ltr">Human</code> מוגדר עם <code dir="ltr">override</code> ומשחרר את המשאבים שבבעלות הגיבור. פעולות שאינן משנות מצב, ובהן <code dir="ltr">getKind</code>, <code dir="ltr">getAttackDamage</code> ו־<code dir="ltr">write</code>, מסומנות <code dir="ltr">const</code>. אין להוסיף <code dir="ltr">const</code> מיותר לערכים פשוטים שמוחזרים בערך.</p>

<p dir="rtl"><code dir="ltr">receiveDamage</code> ממומשת ב־<code dir="ltr">Character</code> להפחתת חיים, ומשמשת את <code dir="ltr">Human</code> ואת <code dir="ltr">Monster</code> בלי דריסה נוספת. גם אופרטור הפחתת הנזק משתמש בה. בתרשים מוצגים רק שדות ופעולות מרכזיים, ובטבלה זו מופיעות כל שש המתודות הטהורות.</p>

<h3 dir="rtl">בעלות על זיכרון</h3>

<table dir="rtl">
<thead>
<tr><th scope="col">בעלים</th><th scope="col">מה מוחזק וכיצד משתחרר</th></tr>
</thead>
<tbody>
<tr><td><code dir="ltr">World</code></td><td><code dir="ltr">Human*</code> יחיד, מערך <code dir="ltr">Monster**</code> ואובייקטי המפלצות שבו, וכן <code dir="ltr">Pet*</code> לפני צירוף. הם משתחררים בסיום משחק או יצירת חדש. <code dir="ltr">LootTable</code> היא שדה בערך ומשתחררת עם העולם.</td></tr>
<tr><td><code dir="ltr">Human</code></td><td><code dir="ltr">Sword*</code> אחד, <code dir="ltr">Pet*</code> אופציונלי ומערך <code dir="ltr">Potion**</code> עם השיקויים שבו. משחררת אותם במפרק. <code dir="ltr">adoptPet</code>(<code dir="ltr">Pet&amp;</code>) היא פעולה פרטית להעברת בעלות מ־<code dir="ltr">World</code>. החלפת חרב ושתיית שיקוי משחררות את הפריט הישן או שנצרך. <code dir="ltr">Skill</code> היא שדה בערך.</td></tr>
<tr><td><code dir="ltr">LootTable</code></td><td>מערך <code dir="ltr">Item**</code> והפריטים שנותרו בתוכו. <code dir="ltr">takeRandom</code> מנתקת פריט ומעבירה את הבעלות למקבל. המפרק מוחק רק את הפריטים שלא חולקו ואת המערך.</td></tr>
<tr><td><code dir="ltr">Interactable</code></td><td><code dir="ltr">World&amp;</code> הוא שדה הפניה קבוע לעולם שיצר את האובייקט. אינו רשאי למחוק את העולם. העולם קיים יותר זמן מכל המפלצות והחיות שמפנות אליו.</td></tr>
</tbody>
</table>

<h3 dir="rtl">מדיניות העתקה</h3>

<p dir="rtl"><code dir="ltr">World</code> היא מנהלת יחידה ואינה ניתנת להעתקה או להעברה, כדי שההפניות אליה יישארו תקינות. גם <code dir="ltr">Human</code>, המייצגת גיבור יחיד, ו־<code dir="ltr">Interactable</code> והישויות הקשורות לעולם אינן ניתנות להעתקה. הפעולות שאינן נתמכות יוצהרו <code dir="ltr">= delete</code> בקובצי הכותרת. יצירת משחק ותחייה נעשות באמצעות <code dir="ltr">World</code> ולא בהעתקת ישויות.</p>

<p dir="rtl"><code dir="ltr">LootTable</code> תומכת בהעתקה עמוקה של הפריטים שנותרו באמצעות <code dir="ltr">clone</code>, עם בנאי העתקה, אופרטור השמה ומפרק. השמה לעצמה בטוחה, וכשל בהקצאה משחרר את מה שכבר הוקצה בלי להשאיר מערך חלקי. מחלקות הערך והפריטים אינן זקוקות למימוש ידני של העתקה אם אין להן משאבים דינמיים בבעלותן.</p>

<h3 dir="rtl">חמישה אופרטורים, ללא ספירת אופרטור השמה</h3>

<table dir="rtl">
<thead>
<tr><th scope="col">חתימה מתוכננת</th><th scope="col">משמעות</th></tr>
</thead>
<tbody>
<tr><td><code dir="ltr">Human&amp; operator+=(int experience)</code></td><td>הוספת ניסיון ועליית רמה לפי הכללים.</td></tr>
<tr><td><code dir="ltr">Character&amp; operator-=(int damage)</code></td><td>קבלת נזק דרך <code dir="ltr">receiveDamage</code> והפחתת חיים עד למינימום 0.</td></tr>
<tr><td><code dir="ltr">Potion&amp; operator[](int index)</code></td><td>גישה מבוקרת לשיקוי קיים. קיימת גם גרסת <code dir="ltr">const</code> המחזירה <code dir="ltr">const</code> <code dir="ltr">Potion&amp;</code>.</td></tr>
<tr><td><code dir="ltr">Item&amp; operator--()</code></td><td>הפחתת עמידות באחת בלי לרדת מתחת ל־0.</td></tr>
<tr><td><code dir="ltr">std::ostream&amp; operator&lt;&lt;(std::ostream&amp; out, const Character&amp; character)</code></td><td>הדפסה פולימורפית באמצעות <code dir="ltr">write</code> והחזרת זרם הפלט.</td></tr>
</tbody>
</table>

<a name="menu"></a>
<h2 dir="rtl">תפריט המשתמש</h2>

<p dir="rtl"><code dir="ltr">main</code> מכילה את לולאת התפריט, קולטת ומאמתת קלט ומציגה את העלילה והודעות הפעולות. <code dir="ltr">World</code> מנהלת את חוקי המשחק, ופעולותיה המשנות מצב אינן כותבות פלט ואינן שומרות זרם פלט. <code dir="ltr">performTurn</code> מחזירה <code dir="ltr">RewardOutcome</code> כדי שהתפריט יציג אם צוידה חרב, נוסף שיקוי, נדחה פרס או שאין פריט זמין. פעולות <code dir="ltr">write</code> ואופרטור הפלט מציגים נתוני אובייקטים ל־<code dir="ltr">std::ostream&amp;</code> שנמסר במפורש.</p>

<table dir="rtl">
<thead>
<tr><th scope="col">אפשרות</th><th scope="col">קלט ותוצאה</th><th scope="col">פעולה עיקרית</th></tr>
</thead>
<tbody>
<tr><td>1. משחק חדש</td><td>קליטת שם ואלמנט. אישור התחלה מחדש אם יש משחק פעיל. הקצאה ואתחול הגיבור, המפלצות וטבלת השלל.</td><td><code dir="ltr">World::newGame</code></td></tr>
<tr><td>2. הצגת מצב הגיבור</td><td>הצגת שם, חיים, קסם, רמה, ניסיון, אזור והתקדמות. ללא שינוי מצב.</td><td><code dir="ltr">World::writeStatus</code></td></tr>
<tr><td>3. בחירת אזור</td><td>קליטת האזור המבוקש. מוצגים רק אזורים שנפתחו, והמעבר מותר מחוץ לקרב.</td><td><code dir="ltr">World::chooseArea</code></td></tr>
<tr><td>4. מפגש עם ישות</td><td>קליטת בחירה מתוך מפלצות חיות או חיה ממתינה באזור. קריאה פולימורפית ל־<code dir="ltr">interact</code> לפתיחת קרב או לצירוף.</td><td><code dir="ltr">World::interactWith</code></td></tr>
<tr><td>5. ביצוע תור קרב</td><td>בחירת אויב חי ותקיפה רגילה או כישור קסם. <code dir="ltr">World</code> מחשבת את התור ומחזירה <code dir="ltr">RewardOutcome</code>. התפריט מציג את התוצאה והמצב המעודכן.</td><td><code dir="ltr">World::performTurn</code></td></tr>
<tr><td>6. הצגת ציוד ושיקויים</td><td>הצגת החרב המצוידת, תוספת הנזק ועמידותה, והשיקויים שנותרו עם האינדקסים שלהם.</td><td><code dir="ltr">World::writeInventory</code></td></tr>
<tr><td>7. שתיית שיקוי</td><td>קליטת אינדקס שיקוי ואימות הטווח. צריכה חד־פעמית ושחזור המד. בקרב זו פעולה הצורכת תור.</td><td><code dir="ltr">World::drinkPotion</code></td></tr>
<tr><td>8. בקשת סיוע מהחיה</td><td>בדיקת קיום חיה וקרב פעיל. הפעלת הבונוס לתקיפה הבאה פעם אחת באותו קרב.</td><td><code dir="ltr">World::requestPetAssist</code></td></tr>
<tr><td>0. יציאה</td><td>סגירת התוכנית ושחרור המשאבים.</td><td><code dir="ltr">main</code></td></tr>
</tbody>
</table>

<p dir="rtl">אפשרות 0 מסיימת את התוכנית ומשחררת את המשאבים. אין להתחיל קרב נוסף במהלך קרב פעיל. לפני יצירת משחק מוצגת הודעה מתאימה בכל פעולה שדורשת גיבור. לאחר סיום העלילה מותר להציג נתונים, להתחיל משחק חדש או לצאת.</p>

<h3 dir="rtl">בדיקת קלט וחריגות</h3>

<p dir="rtl">נבדקים סוג הערך, הטווח, אורך השם ומצב המשחק. שם ריק, ערך שאינו מספר, אינדקס חסר או אזור נעול גורמים להודעת שגיאה ולחזרה לבחירה. <code dir="ltr">main</code> מטפלת בחריגות הצפויות, וכשל בהקצאה אינו גורם לדליפת משאבים. אין להמשיך לבצע תור לאחר פעולה שנכשלה.</p>

<a name="course"></a>
<h2 dir="rtl">מיפוי לדרישות חלק א׳</h2>

<p dir="rtl">המיפוי מבוסס על דרישות חלק א׳ במסמך 10216<code dir="ltr">_project.pdf</code>, עמוד 2, ועל דגשי איכות הקוד בעמוד 4. הטבלה מתארת את המענה בתכנון המעודכן.</p>

<table dir="rtl">
<thead>
<tr><th scope="col">דרישה</th><th scope="col">המענה בתכנון</th></tr>
</thead>
<tbody>
<tr><td>לפחות 10 מחלקות</td><td>11 מחלקות, כמפורט בטבלת המחלקות ובתרשים המאוחד.</td></tr>
<tr><td>לפחות 3 ירושות, מהן אחת מרובה</td><td>6 קשרי ירושה. <code dir="ltr">Monster</code> יורשת <code dir="ltr">Character</code> ו־<code dir="ltr">Interactable</code>.</td></tr>
<tr><td>לפחות מחלקה אבסטרקטית אחת</td><td><code dir="ltr">Character</code>, <code dir="ltr">Interactable</code> ו־<code dir="ltr">Item</code>, עם 6 מתודות וירטואליות טהורות במפורש.</td></tr>
<tr><td>2 מחלקות עם הקצאות דינמיות</td><td><code dir="ltr">World</code>, <code dir="ltr">Human</code> ו־<code dir="ltr">LootTable</code> בעלות על משאבים דינמיים מוגדרים.</td></tr>
<tr><td>2 מחלקות המכילות מחלקות אחרות</td><td><code dir="ltr">World</code> מכילה <code dir="ltr">LootTable</code> בערך. <code dir="ltr">Human</code> מכילה <code dir="ltr">Skill</code> בערך.</td></tr>
<tr><td>2 מחלקות עם מערכים, אחד הטרוגני</td><td><code dir="ltr">World::monsters</code>, <code dir="ltr">LootTable::items</code> ו־<code dir="ltr">Human::potions</code>. מערך השלל מכיל <code dir="ltr">Sword</code> ו־<code dir="ltr">Potion</code> דרך <code dir="ltr">Item*</code>.</td></tr>
<tr><td>לפחות שדה הפניה אחד</td><td><code dir="ltr">Interactable::world</code> הוא <code dir="ltr">World&amp;</code> שאינו בעלים, עם זמן חיים מוגדר.</td></tr>
<tr><td>5 אופרטורים מלבד השמה</td><td>הוספת ניסיון, קבלת נזק, גישה לשיקוי, שחיקת עמידות והדפסת <code dir="ltr">Character</code>.</td></tr>
<tr><td>8 פעולות <code dir="ltr">main</code> עם קלט והצגה</td><td>8 אפשרויות עבודה בתפריט, בנוסף ליציאה, עם קלט ותוצאה מוגדרים.</td></tr>
<tr><td>סיפור ותרשים מחלקות</td><td>סיפור מלא, חוקי משחק, תחומי אחריות ותרשים מאוחד אחד עם ירושות, הכלות וריבוי.</td></tr>
</tbody>
</table>

<h3 dir="rtl">קובצי הכותרת והקומפילציה להגשה</h3>

<p dir="rtl">נוסף לאפיון יש להגיש קובצי כותרת לכל 11 המחלקות, עם הצהרות בנאים, מפרקים, פעולות העתקה לפי הצורך, פעולות <code dir="ltr">get</code>/<code dir="ltr">set</code> נחוצות, הגנה מהכללה כפולה ושימוש מתאים ב־<code dir="ltr">const</code>. יש להשלים את <code dir="ltr">main</code> עם שמונה הפעולות והטיפול בקלט. בחלק א׳ נדרשת קומפילציה ללא אזהרות ושגיאות, ללא קישור למימושים שטרם נכתבו. אין להשתמש ב־<code dir="ltr">STL</code> או ב־<code dir="ltr">templates</code> בחלק זה.</p>

<p dir="rtl">הכותרות המעודכנות נמצאות בענף ברירת המחדל <code dir="ltr">master</code>, עם הצהרות בלבד. ענף <code dir="ltr">implementation</code> מכיל את הכותרות התואמות, קובצי המימוש, <code dir="ltr">main</code> ובדיקות המשחק. לפני הגשה יש לבצע את בדיקת הקומפילציה הנדרשת לחלק א׳. בדיקות ההרצה של המימוש אינן מחליפות את בדיקת קובצי ההגשה.</p>

<p dir="rtl">המסמך מיועד להיקף של זוג. עבודה בשלישייה מחייבת היקף של 150% לפי דף ההנחיות. לפני ההגשה יש להשלים את שמות המגישים, להשתמש בשם קובץ לפי הנחיות הקורס, לקבל את אישור המרצה ולעקוב אחר ההבהרות ב־<code dir="ltr">Moodle</code> ובערוץ ההגשה שנקבע בקורס.</p>

<a name="run"></a>
<h2 dir="rtl">הרצה ובדיקות</h2>

<p dir="rtl">ענף <code>master</code> מכיל את כותרות האפיון. הגרסה הניתנת להרצה נמצאת בענף <a href="https://github.com/DanielKatzman/The-journy-to-the-magical-castle/tree/implementation"><code>implementation</code></a>.</p>

<h3 dir="rtl">Visual Studio</h3>

<p dir="rtl">בענף <code>implementation</code> פותחים את <a href="The_Journy_To_The_Magical_Castle.slnx">קובץ הפתרון</a>. נדרשת סביבת <code>Desktop development with C++</code> עם ערכת הכלים <code>v145</code>. בוחרים <code>Debug / x64</code> ולוחצים על <kbd>Ctrl</kbd>+<kbd>F5</kbd>.</p>

<h3 dir="rtl">CMake ב־Linux או ב־macOS</h3>

<p dir="rtl">מריצים את הפקודות מתיקיית המאגר בענף <code dir="ltr">implementation</code>, בסביבה עם מהדר <code dir="ltr">C++</code>20 ו־<code dir="ltr">CMake</code> מגרסה 3.16.</p>

```bash
cmake -S . -B build
cmake --build build
./build/castle
```

<h3 dir="rtl">בדיקות המשחק</h3>

<p dir="rtl">הבדיקות מכסות רמת פרסים, העברת בעלות, עליית רמה ופעולות לא חוקיות. הן מריצות 600 מסעות עם ערכי אתחול קבועים לאקראיות בשני מסלולי הסיפור ובשלושת האלמנטים. <a href="https://github.com/DanielKatzman/The-journy-to-the-magical-castle/blob/implementation/tests/game_tests.cpp">קוד הבדיקות</a></p>

```bash
(cd build && ctest --output-on-failure)
```

<h3 dir="rtl">מבנה המאגר</h3>

<p dir="rtl">הכותרות וקובצי המימוש של המחלקות מאורגנים לפי שם המחלקה בתיקיית <a href="The_Journy_To_The_Magical_Castle/">הפרויקט</a>. קובצי הפתרון והפרויקט משותפים לצוות. <a href=".gitignore"><code>.gitignore</code></a> מחריג העדפות משתמש ותוצרי קומפילציה.</p>

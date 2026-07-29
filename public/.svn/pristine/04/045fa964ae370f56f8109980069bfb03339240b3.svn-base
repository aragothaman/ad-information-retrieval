"""
Copyright 2016, University of Freiburg.
Chair of Algorithms and Data Structures.
Hannah Bast <bast@cs.uni-freiburg.de>
"""

import sqlite3

db = sqlite3.connect("film+spouse.db")
cursor = db.cursor()
cursor.execute("""
SELECT spouse.partner1, spouse.partner2, film1.film
FROM   spouse, film AS film1, film AS film2
WHERE  spouse.partner1 = film1.actor
AND    spouse.partner2 = film2.actor
AND    film1.film = film2.film
""")
for row in cursor.fetchall():
    entries = [str(entry) for entry in row]
    print("\t".join(entries))

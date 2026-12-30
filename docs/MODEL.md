# Buddhist Era Calendar · model

[Reference manual, reconstruction and verification (PDF)](GUIDE.pdf)

Buddhist years can follow several regional traditions. This resource implements the modern Thai-style numeric era superimposed on a proleptic Gregorian date. In particular it represents a solar convention. Religious observances based on lunar phases require a different chronology.

Take the Gregorian date, add 543 to its astronomical year and leave both month and day untouched. Invert by subtracting 543. Apply Gregorian month lengths and year changes using the recovered year. Keep auxiliary zero and the signed era number even at and before the projected origin.

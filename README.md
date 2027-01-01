# Buddhist Era Calendar

Buddhist years can follow several regional traditions. This resource implements the modern Thai-style numeric era superimposed on a proleptic Gregorian date. In particular it represents a solar convention. Religious observances based on lunar phases require a different chronology.

The InfiltratorOS calendar resource `buddhist` implements the rules in the [Buddhist Era Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=13) from page 13
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Buddhist Era Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

No April New Year transition, lunations, Vesak computation or national calendar adoption is implied. Treat this as a continuous projection.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Buddhist Era.so` and `/System/Resources/Manuals/Calendars/Buddhist Era.pdf`. The package identifier remains `calendar-buddhist`.

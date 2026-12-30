# Buddhist Era Calendar

Buddhist years can follow several regional traditions. This resource implements the modern Thai-style numeric era superimposed on a proleptic Gregorian date. In particular it represents a solar convention. Religious observances based on lunar phases require a different chronology.

The InfiltratorOS calendar resource `buddhist` implements the [Buddhist Era Calendar reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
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

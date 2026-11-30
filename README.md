c-ares for Unikraft
===================

This port requires musl with networking support and an Internet socket
provider chosen by the application. Enable `LIBCARES` and configure a valid
ukrandom entropy source. IPv6 is optional.

Applications previously using newlib must migrate to musl.

Please refer to the `README.md` as well as the documentation in the `doc/`
subdirectory of the main unikraft repository for further information.

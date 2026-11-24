# amp-hal-st

[![Linting & Formatting](https://github.com/philips-software/amp-hal-st/actions/workflows/linting-formatting.yml/badge.svg)](https://github.com/philips-software/amp-hal-st/actions/workflows/linting-formatting.yml) [![OpenSSF Scorecard](https://api.securityscorecards.dev/projects/github.com/philips-software/amp-hal-st/badge)](https://api.securityscorecards.dev/projects/github.com/philips-software/amp-hal-st)

**Description**: amp-hal-st is a HAL (Hardware Abstraction Layer) implementation for a range of [ST](https://st.com) ARM Cortex-based micro-controllers. amp-hal-st implements the interfaces defined as part of [EmbeddedInfraLib].

## Dependencies

amp-hal-st requires:
- [EmbeddedInfraLib].

## How to build the software

amp-hal-st cannot be built by-itself, it must be built as part of a larger project. This paragraph describes how to add amp-hal-st to a CMake build-system, using [EmbeddedInfraLib].

> CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.21)

project(MyProject VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(
    emil
    GIT_REPOSITORY https://github.com/philips-software/embeddedinfralib.git
    GIT_TAG        main
)

FetchContent_Declare(
    halst
    GIT_REPOSITORY https://github.com/philips-software/amp-hal-st.git
    GIT_TAG        main
)

FetchContent_MakeAvailable(emil halst)

add_executable(myprogram Main.cpp)

target_link_libraries(myprogram PUBLIC
    infra.event
    hal_st.stm32fxxx
)

halst_target_default_linker_scripts(myprogram)
halst_target_default_init(myprogram)

```

## How to test the software

Due to the nature of amp-hal-st: a HAL implementation, there are no included automated tests. Testing should be done in-context on the target hardware.

### GATT transmit backpressure

When a characteristic update exhausts the shared ST transmit pool,
`GattServerSt` returns `UpdateStatus::pending`. `GattServerCharacteristicImpl`
retains the update without scheduling repeated retries. The
`ACI_GATT_TX_POOL_AVAILABLE_EVENT` wakes pending updates when buffers become
available. Other backends can continue using `UpdateStatus::retry` for
dispatcher-based retries.
Pool-available notifications schedule a coalesced dispatcher action; updates
are not retried inside the ST stack event callback.
Pending updates are discarded on disconnection without calling their success
callbacks, so they cannot be replayed on a later connection.

On hardware, exhaust the transmit pool with notifications, verify that pending
updates resume on pool-available events, and verify reconnects and simultaneous
updates of multiple characteristics.
`TracingGattServerSt` reports each update as `accepted`, `waiting for TX pool`,
or `failed`, and reports `TX pool available` with the available buffer count.
An accepted update means the stack accepted it, not that the peer consumed it.

### BLE peripheral PHY

`GapPeripheralSt` requests the LE 2M PHY for both transmit and receive after each
successful connection. Legacy advertising and the initial connection still use
LE 1M. The negotiated PHY depends on the peer and controller; a peer without
LE 2M support can remain connected on LE 1M.

On target hardware, use `TracingGapPeripheralSt` to inspect the PHY update status
and negotiated TX/RX PHY values (`1` for LE 1M, `2` for LE 2M). Verify connections
with both a 2M-capable peer and a 1M-only peer, including reconnections.
Successful PHY updates also print `LE 2M active in both directions` when both
TX and RX use LE 2M. Failed updates report that the negotiated PHY is not confirmed.

## Community

This project uses a [code-of-conduct](CODE_OF_CONDUCT.md) to define expected conduct in our community. Instances of abusive, harassing, or otherwise unacceptable behavior may be reported by contacting a project [maintainer](.github/CODEOWNERS)

## Changelog

See the [changelog](CHANGELOG.md) for more info on what's been changed.

## Contributing

Please refer to our [contributing](CONTRIBUTING.md) guide when you want to contribute to this project.

## License

amp-hal-st is licensed under the [MIT](https://choosealicense.com/licenses/mit/) [license](LICENSE) except the files and/or directories named in the [notice](NOTICE) file.

[EmbeddedInfraLib]: https://github.com/philips-software/embeddedinfralib

# Compatibility and implementation scope

## Build targets

The native project is configured for both Android ABIs:

- `armeabi-v7a` (32-bit ARM)
- `arm64-v8a` (64-bit ARM)

The requested GTA SA Android releases are 2.00 and 2.10. They remain separate validation targets; a successful native-library build does not prove runtime compatibility with either game release.

## Safe UI scope

This branch is limited to a generic, draw-only radial menu foundation:
- radial positioning and icon rendering;
- caller-provided textures and screen coordinates;
- no game-memory access, gameplay hooks, weapon selection, or action execution.

The renderer is deliberately passive. A future host integration must only connect it to benign navigation or non-violent UI actions.

## Validation status

No APK or in-game compatibility claim is made by this source-only change. Each ABI and each requested game release requires separate device testing.

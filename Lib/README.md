# Objective-C secure runtime

`BrainCloudNative.xcframework` and `include/braincloud/BrainCloudNative.h` were built and synced from `braincloud-objc-secure` commit `bf13da19f3a0266a0d9677d1dfecd202f0716b50`.

From the brainCloud client master checkout, build and sync with:

```sh
node bccm build braincloud-objc-secure
node bccm syncsdk braincloud-objc-secure
```

The framework includes macOS, iOS device, and iOS simulator slices. The sync command also copies the macOS setup tool to `tools/setup/mac/`.

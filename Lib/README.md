# Objective-C secure runtime

`BrainCloudNative.xcframework` was built from `braincloud-objc-secure` commit
`8b3c591bf4858b9684f2e6249ee11d0b82ec2ef4`. The runtime header is unchanged
from that revision. The signed and notarized `tools/setup/mac/braincloud_setup`
was built from `bf13da19f3a0266a0d9677d1dfecd202f0716b50`.

From the brainCloud client master checkout, build with:

```sh
node bccm build braincloud-objc-secure
```

The framework includes macOS and device and simulator slices for iOS, tvOS,
visionOS, and watchOS. Use `node bccm syncsdk braincloud-objc-secure` when
refreshing both the framework and the signed setup tool. To refresh only the
framework, copy the built xcframework into this directory.

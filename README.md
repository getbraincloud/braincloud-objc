# brainCloud Objective-C/Swift Library

Thanks for downloading the brainCloud Objective-C/Swift client library! Here are a few notes to get you started. Further information about the brainCloud API, including example Tutorials can be found here:

http://getbraincloud.com/apidocs/

If you haven't signed up or you want to log into the brainCloud portal, you can do that here:

https://portal.braincloudservers.com/

## Releases

Package | Description
 ---- | ----
[**Cocoapod**](https://cocoapods.org/pods/BrainCloud) | 	Cocoapod for AppleTV, iOS, OSX
[**brainCloudClient_ObjC_X.X.X.X.zip**](https://github.com/getbraincloud/braincloud-objc/releases) | Apple libraries for AppleTV, iOS, OSX


## Example Projects

Examples of using brainCloud in your Swift Projects can be found [here](https://github.com/getbraincloud/examples-swift).


## Installation

The library is distributed through `CocoaPods`. In order to install the library, simply add the following to your `Podfile`.

```ruby
pod 'BrainCloud'
```

Note that if you're using Cocoapods 1.0.0 and the use_frameworks! flag, please refer to the project setup page for additional information:

http://getbraincloud.com/apidocs/tutorials/objective-c-tutorials/

If you're a newcomer to the `CocoaPods` world, you can find documentation on how to set up your Xcode project here:

https://guides.cocoapods.org/

## Firebase App Check

The host app fetches an App Check token using Firebase's iOS SDK and supplies it before authenticating:

```objc
[[client authenticationService] setAppCheckToken:appCheckToken];
// Authenticate using your usual authentication method.
```

The token is copied into memory and included as `appCheckToken` in subsequent authenticate request data. Refresh it from the host app before it expires and before reconnecting. Call the setter on the same thread as authentication; requests already queued retain their original token. Pass `nil` or `@""` to clear it. When unset, the authenticate request is unchanged. No Firebase dependency is added to this SDK.

This API requires the matching BrainCloudCpp implementation with `setAppCheckToken`; use the updated C++ SDK when building locally and release the matching C++ pod before publishing this wrapper.

## Troubleshooting

Here are a few common errors that you may see on your first attempt to connect to brainCloud.

- **App id not set**: Verify you've set up the app id and app secret correctly in the `initialize()` method.
- **Platform not enabled**: Verify you've enabled your platform on the portal.

If you're still having issues, log into the portal and give us a shout through the help system (bottom right icon with the question mark and chat bubble).

## brainCloud Summary

brainCloud is a ready-made back-end platform for the development of feature-rich games, apps and things. brainCloud provides the features you need – along with comprehensive tools to support your team during development, testing and user support.

brainCloud consists of:
- Cloud Service – an advanced, Software-as-a-Service (SaaS) back-end
- Client Libraries – local client libraries (SDKs)
- Design Portal – a portal that allows you to design and debug your apps
- brainCloud Architecture

![architecture](/Screenshots/bc-architecture.png?raw=true)

## What's the difference between the brainCloud Wrapper and the brainCloud Client?
The wrapper contains quality of life improvement around the brainCloud Client. It may contain device specific code, such as serializing the user's login id on an Android or iOS device.
It is recommended to use the wrapper by default.

![wrapper](/Screenshots/bc-wrapper.png?raw=true)

## How do I initialize brainCloud?

To configure an app for iOS, macOS, tvOS, visionOS, or watchOS, run the brainCloud setup
tool on your Mac from the app's project directory after installing the pod:

```sh
Pods/BrainCloud/tools/setup/mac/braincloud_setup .
```

Sign in, select your team and app, and select any child apps the app uses. Setup generates
`braincloud.cfg` and its matching `braincloud_tuning.c`. Add the config to your app target's
**Copy Bundle Resources** and the tuning file to **Compile Sources**. Keep the generated pair
out of public source control.

```objective-c
BrainCloudWrapper *wrapper = [[BrainCloudWrapper alloc] init];
if (![wrapper initialize]) {
    // Check the setup diagnostic in the log before making brainCloud requests.
    return;
}
```

The wrapper looks for `braincloud.cfg` in the main bundle, then the working directory, and
then beside the executable. For a macOS command-line target, compile the tuning source into the
executable and place the config in the working directory or beside that executable.

Leave the optional wrapper name empty when upgrading a live app unless you intend to change
the prefix used for saved anonymous and profile IDs. Use distinct wrapper names when multiple
instances need separate saved identities.

## How do I keep the brainCloud SDK updating?
In your project's update loop, you're going to want to update brainCloud client so it can check for responses.

To do this, you need to call runCallbacks.

```objective_c
[_bc runCallbacks];
```

## How do I authenticate a user with brainCloud?
The simplest form of authenticating with brainCloud Wrapper is an Anonymous Authentication.
```objective_c
[_bc authenticateAnonymous:_successBlock errorCompletionBlock:_failureBlock cbObject:nil];
```
This method will create an account, and continue to use a locally saved anonymous id.

Your _successBlock and _failureBlock will contain the blocks needed to react to the brainCloud Server response.



To login with a specfic anonymous id, use the brainCloud client.
```objective_c
[[[_bc getBCClient] authenticationService] setAnonymousID:_anonymousId]; // re-use an Anon id
[[[_bc getBCClient] authenticationService] setAnonymousID:[[[_bc getBCClient] authenticationService] generateAnonymousId]]; // or generate a new one
[[[[_bc getBCClient] authenticationService] authenticateAnonymous:_forceCreate completionBlock:_successBlock errorCompletionBlock:_failureBlock cbObject:nil]];
```
Setting _forceCreate to false will ensure the user will only login to an existing account. Setting it to true, will allow the user to register a new account

## How do I attach an email to a user's brainCloud profile?
After having the user create an anonymous with brainCloud, they are probably going to want to attach an email or username, so their account can be accessed via another platform, or when their local data is discarded.
Attaching email authenticate would look like this.
```objective_c
[[_bc identityService] attachEmailIdentity:_email
                       authenticationToken:_password
                           completionBlock:_successCallback
                      errorCompletionBlock:_failureCallback
                                  cbObject:nil];
```
There are many authentication types. You can also merge profiles and detach idenities. See the brainCloud documentation for more information:
http://getbraincloud.com/apidocs/apiref/?java#capi-auth

### Asynchronous App Check token provider

Register `setAppCheckTokenProvider` on the authentication service to obtain a current
opaque token for every authentication, including retries and automatic reconnects.
The provider takes precedence over `setAppCheckToken`; removing it restores the
stored-token behavior. Neither SDK depends on Firebase.

The provider is invoked on the authentication thread and may complete on any thread.
Keep calling `runCallbacks` (REST or ALL): it processes results and a 30-second timeout.
An error or empty token fails authentication locally with status 400 and reason 90300
(`CLIENT_APP_CHECK_TOKEN_ERROR`), without sending the request or using the stored token.
Only the first completion is accepted. Resetting communication or destroying the client
silently discards pending requests; late completions are ignored. Configure providers
on the SDK thread and avoid strong ownership cycles. Provider replacement affects new
requests; requests already waiting retain their original provider.

```objc
[client.authenticationService setAppCheckTokenProvider:^(BCAppCheckTokenCompletion completion) {
    // Fetch through your app's token service, then call completion(token, error).
    [myTokenService fetchTokenWithCompletion:completion];
}];
// Restore the manually supplied token:
[client.authenticationService setAppCheckTokenProvider:nil];
```

Use a matching C++ SDK version that includes this provider API.

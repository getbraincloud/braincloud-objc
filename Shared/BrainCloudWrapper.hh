// Copyright 2026 bitHeads, Inc. All Rights Reserved.

#pragma once
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdocumentation"

#import <Foundation/Foundation.h>
#import "BrainCloudClient.hh"

@interface BrainCloudWrapper : NSObject

#pragma mark - Properties

/**
 * The stored anonymous id
 */
@property (copy, nonatomic) NSString *storedAnonymousId;

/**
 * The stored profile id
 */
@property (copy, nonatomic) NSString *storedProfileId;

/**
 * The stored authentication type (unused)
 */
@property (copy, nonatomic) NSString *storedAuthenticationType;

/**
 * For non-anonymous authentication methods, a profile id will be passed in
 * when this value is set to false. This will generate an error on the server
 * if the profile id passed in does not match the profile associated with the
 * authentication credentials. By default, this value is true.
 */
@property (nonatomic) BOOL alwaysAllowProfileSwitch;

/**
 * Initializes the brainCloud Wrapper
 */
- (instancetype) init;

/**
 * Initializes the brainCloud Wrapper
 *
 * @param wrapperName value used to differentiate saved wrapper data
 *
 */
- (instancetype) init: (NSString*) wrapperName;

/**
 * Method returns an instance of the BrainCloudClient.
 *
 * @return An instance of the BrainCloudClient.
 *
 */
- (BrainCloudClient *) getBCClient;

/**
 * Initializes the client using braincloud.cfg and the app's compiled tuning.
 *
 * @return YES if initialization succeeds, or NO if the config cannot be loaded.
 */
- (BOOL)initialize;

/**
 * Method initializes the BrainCloudClient.
 *
 * @param serverUrl The url to the brainCloud server
 * @param secretKey The secret key for your app
 * @param appId The app id
 * @param appVersion The version
 * @param companyName The company name used in the keychain for storing anonymous and profile ids.
 *                    You are free to pick anything you want.
 * @param appName The app name used in teh keychain for storing anonymous and profile ids.
 *                You are free to pick anything you want.
 *
 */
- (void)initialize:(NSString *)serverUrl
         secretKey:(NSString *)secretKey
             appId:(NSString *)appId
        appVersion:(NSString *)appVersion
       companyName:(NSString *)companyName
           appName:(NSString *)appName;

/**
 * Method initializes the BrainCloudClient with a map of appid->secretkey
 *
 * @param serverUrl The url to the brainCloud server
 * @param defaultAppId The app id
 * @param secretMap All app ids to secret keys used by this application
 * @param appVersion The version
 * @param companyName The company name used in the keychain for storing anonymous and profile ids.
 *                    You are free to pick anything you want.
 * @param appName The app name used in teh keychain for storing anonymous and profile ids.
 *                You are free to pick anything you want.
 *
 */
- (void)initializeWithApps:(NSString *)serverURL
              defaultAppId:(NSString *)defaultAppId
                 secretMap:(NSDictionary *)secretMap
                appVersion:(NSString *)appVersion
               companyName:(NSString *)companyName
                   appName:(NSString *)appName;

/**
 * Authenticate a user anonymously with brainCloud - used for apps that don't want to bother
 * the user to login, or for users who are sensitive to their privacy
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param forceCreate  Should a new profile be created if it does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)authenticateAnonymous:(BCCompletionBlock)completionBlock
         errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                     cbObject:(BCCallbackObject)cbObject;

- (void)authenticateAnonymous:(BCCompletionBlock)completionBlock
         errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                     cbObject:(BCCallbackObject)cbObject
                    forceCreate:(BOOL)forceCreate;

/**
 * Authenticate the user with a custom Email and Password.  Note that the client app
 * is responsible for collecting (and storing) the e-mail and potentially password
 * (for convenience) in the client data.  For the greatest security,
 * force the user to re-enter their * password at each login.
 * (Or at least give them that option).
 *
 * Note that the password sent from the client to the server is protected via SSL.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param email  The e-mail address of the user
 * @param password  The password of the user
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)authenticateEmailPassword:(NSString *)email
                         password:(NSString *)password
                      forceCreate:(BOOL)forceCreate
                  completionBlock:(BCCompletionBlock)completionBlock
             errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                         cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user via cloud code (which in turn validates the supplied credentials against an
 * external system).
 * This allows the developer to extend brainCloud authentication to support other backend
 * authentication systems.
 *
 * Service Name - Authenticate
 * Server Operation - Authenticate
 *
 * @param userid The user id
 * @param token The user token (password etc)
 * @param externalAuthName The name of the cloud script to call for external authentication
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 *
 * @returns Runs the completion block on success, errorCompletion block on failure
 */
- (void)authenticateExternal:(NSString *)userId
         authenticationToken:(NSString *)authToken
  externalAuthenticationName:(NSString *)externalAuthName
                 forceCreate:(BOOL)forceCreate
             completionBlock:(BCCompletionBlock)completionBlock
        errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                    cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user with brainCloud using their Facebook Credentials
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param externalId The facebook id of the user
 * @param authenticationToken The validated token from the Facebook SDK
 *                            (that will be further validated when sent to the bC service)
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)authenticateFacebook:(NSString *)externalId
         authenticationToken:(NSString *)authToken
                 forceCreate:(BOOL)forceCreate
             completionBlock:(BCCompletionBlock)completionBlock
        errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                    cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using their Game Center Id (legacy support only, not recommended).
 *
 * Service Name - authenticationV2
 * Service Operation - AUTHENTICATE
 *
 * @param gameCenterId The user's Game Center Id which can be the playerId, gamePlayerId,
 *                     or teamPlayerId from the localPlayer object.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response.
 * @param errorCompletionBlock Block to call on return of unsuccessful server response.
 * @param cbObject User object sent to the completion blocks.
 *
 * @returns Performs the success callback on success, failure callback on failure.
 *
 * @deprecated This version of the method requires a compatibility flag on brainCloud to be enabled and is
 *             only included for legacy support.
 *             Use the overloaded method which includes proper Game Center account verification.
 *             We will be removing this method in a future client release of our brainCloud libraries.
 *
 */
- (void)authenticateGameCenter:(NSString *)gameCenterId
             forceCreate:(BOOL)forceCreate
         completionBlock:(BCCompletionBlock)completionBlock
    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                cbObject:(BCCallbackObject)cbObject
__attribute__((deprecated));

/**
 * Authenticate the user using their Game Center Id and identity verification signature.
 *
 * Service Name - authenticationV2
 * Service Operation - AUTHENTICATE
 *
 * @param gameCenterId The user's Game Center Id which can be the playerId, gamePlayerId, or teamPlayerId from the localPlayer object.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param timestamp The timestamp value returned as part of the identity verification signature fetch from Game Center.
 *                  Required for modern Game Center verification.
 * @param publicKeyUrl The publicKeyUrl value returned as part of the identity verification signature fetch from Game Center.
 *                     Required for modern Game Center verification.
 * @param signature The raw signature bytes returned as part of the identity verification signature fetch from Game Center.
 *                  Required for modern Game Center verification.
 * @param salt The raw salt bytes returned as part of the identity verification signature fetch from Game Center.
 *             Required for modern Game Center verification.
 * @param teamPlayerId Optional for Game Center verification; only required when gameCenterId is set to a value other than
 *                     teamPlayerId (e.g. playerId), so that brainCloud can still associate the user with their team-scoped identity.
 * @param completionBlock Block to call on return of successful server response.
 * @param errorCompletionBlock Block to call on return of unsuccessful server response.
 * @param cbObject User object sent to the completion blocks.
 *
 * @returns Performs the success callback on success, failure callback on failure.
 *
 */
- (void)authenticateGameCenter:(NSString *)gameCenterId
             forceCreate:(BOOL)forceCreate
               timestamp:(uint64_t)timestamp
            publicKeyUrl:(NSURL *)publicKeyUrl
               signature:(NSData *)signature
                    salt:(NSData *)salt
            teamPlayerId:(NSString *)teamPlayerId
         completionBlock:(BCCompletionBlock)completionBlock
    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using a google userid(email address) and google authentication token.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param userid  String representation of google+ userid (email)
 * @param token  The authentication token derived via the google apis.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns   performs the success callback on success, failure callback on failure
 *
 */
- (void)authenticateGoogle:(NSString *)userId
                     token:(NSString *)token
               forceCreate:(BOOL)forceCreate
           completionBlock:(BCCompletionBlock)completionBlock
      errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                  cbObject:(BCCallbackObject)cbObject;
/**
 * Authenticate the user using a google openId
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param googleUserAccountEmail  The email associated with the google user
 * @param idToken  The account idToken. Gotten with calls like requestIdToken
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)authenticateGoogleOpenId:(NSString *)googleUserAccountEmail
                         idToken:(NSString *)idToken
                     forceCreate:(BOOL)forceCreate
                 completionBlock:(BCCompletionBlock)completionBlock
            errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                        cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using their Apple account and identityToken.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param appleUserId String of the apple accounts user Id OR email
 * @param identityToken The identityToken confirming users identity
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)authenticateApple:(NSString *)appleUserId
            identityToken:(NSString *)identityToken
              forceCreate:(BOOL)forceCreate
          completionBlock:(BCCompletionBlock)completionBlock
     errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                 cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using an epicAccountId and their authIdToken.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param epicAccountId LocalUserId retrieved from the EOS AuthInterface's Login method.
 * @param authIdToken IdToken string from the EOS AuthInterface's CopyIdToken method.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)authenticateEpicGames:(NSString *)epicAccountId
                  authIdToken:(NSString *)authIdToken
                  forceCreate:(BOOL)forceCreate
              completionBlock:(BCCompletionBlock)completionBlock
         errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                     cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using a steam userid and session ticket
 * (without any validation on the userid).
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param userid  String representation of 64 bit steam id
 * @param sessionticket  The session ticket of the user (hex encoded)
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns   performs the success callback on success, failure callback on failure
 *
 */
- (void)authenticateSteam:(NSString *)userId
            sessionTicket:(NSString *)sessionticket
              forceCreate:(BOOL)forceCreate
          completionBlock:(BCCompletionBlock)completionBlock
     errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                 cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user for Ultra.
 *
 * Service Name - Authenticate
 * Server Operation - Authenticate
 *
 * @param ultraUsername it's what the user uses to log into the Ultra endpoint initially
 * @param ultraIdToken The "id_token" taken from Ultra's JWT.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)authenticateUltra:(NSString *)ultraUsername
             ultraIdToken:(NSString *)ultraIdToken
              forceCreate:(BOOL)forceCreate
          completionBlock:(BCCompletionBlock)completionBlock
     errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                 cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using a Twitter userid, authentication token, and secret from Twitter.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param userid  String representation of Twitter userid
 * @param token  The authentication token derived via the Twitter apis.
 * @param secret  The secret given when attempting to link with Twitter
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns   runs the completion block on success, errorCompletion block on failure
 *
 */
- (void)authenticateTwitter:(NSString *)userId
                      token:(NSString *)token
                     secret:(NSString *)secret
                forceCreate:(BOOL)forceCreate
            completionBlock:(BCCompletionBlock)cb
       errorCompletionBlock:(BCErrorCompletionBlock)ecb
                   cbObject:(BCCallbackObject)cbObject;

/**
 * Authenticate the user using a userid and password (without any validation on the userid).
 * Similar to AuthenticateEmailPassword - except that that method has additional features to
 * allow for e-mail validation, password resets, etc.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param email  The e-mail address of the user
 * @param password  The password of the user
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)authenticateUniversal:(NSString *)userid
                     password:(NSString *)password
                  forceCreate:(BOOL)forceCreate
              completionBlock:(BCCompletionBlock)completionBlock
         errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                     cbObject:(BCCallbackObject)cbObject;

/**
 * A generic Authenticate method that translates to the same as calling a specific one, except it takes an extraJson
 * that will be passed along to pre- or post- hooks.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param authenticationType Universal, Email, Facebook, etc
 * @param ids Auth IDs structure
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param extraJson Additional to piggyback along with the call, to be picked up by pre- or post- hooks.
 *                  Leave empty string for no  extraJson.
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)authenticateAdvanced:(AuthenticationTypeObjc *)authenticationType
           authenticationIds:(AuthenticationIdsObjc *)authenticationIds
                 forceCreate:(BOOL)forceCreate
                   extraJson:(NSString *)extraJson
             completionBlock:(BCCompletionBlock)completionBlock
        errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                    cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user with a custom Email and Password.  Note that the client app
 * is responsible for collecting (and storing) the e-mail and potentially password
 * (for convenience) in the client data.  For the greatest security,
 * force the user to re-enter their * password at each login.
 * (Or at least give them that option).
 *
 * Note that the password sent from the client to the server is protected via SSL.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_email  The e-mail address of the user
 * @param in_password  The password of the user
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 */
- (void)smartSwitchAuthenticateEmailPassword:(NSString *)email
                                    password:(NSString *)password
                                 forceCreate:(BOOL)forceCreate
                             completionBlock:(BCCompletionBlock)completionBlock
                        errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                                    cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user via cloud code (which in turn validates the supplied credentials against an external system).
 * This allows the developer to extend brainCloud authentication to support other backend authentication systems.
 *
 * Service Name - Authenticate
 * Server Operation - Authenticate
 *
 * @param userid The user id
 * @param token The user token (password etc)
 * @param externalAuthName The name of the cloud script to call for external authentication
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 *
 * @returns   performs the in_success callback on success, in_failure callback on failure
 */
- (void)smartSwitchAuthenticateExternal:(NSString *)userId
                    authenticationToken:(NSString *)authToken
             externalAuthenticationName:(NSString *)externalAuthName
                            forceCreate:(BOOL)forceCreate
                        completionBlock:(BCCompletionBlock)completionBlock
                   errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                               cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user with brainCloud using their Facebook Credentials
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_fbUserId The facebook id of the user
 * @param in_fbAuthToken The validated token from the Facebook SDK
 *                       (that will be further validated when sent to the bC service)
 * @param in_forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 */
- (void)smartSwitchAuthenticateFacebook:(NSString *)externalId
                    authenticationToken:(NSString *)authToken
                            forceCreate:(BOOL)forceCreate
                        completionBlock:(BCCompletionBlock)completionBlock
                   errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                               cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using their Game Center Id (legacy support only, not recommended).
 *
 * Service Name - authenticationV2
 * Service Operation - AUTHENTICATE
 *
 * @param gameCenterId The user's Game Center Id which can be the playerId, gamePlayerId, or teamPlayerId from the localPlayer object.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response.
 * @param errorCompletionBlock Block to call on return of unsuccessful server response.
 * @param cbObject User object sent to the completion blocks.
 *
 * @returns Performs the success callback on success, failure callback on failure.
 *
 * @deprecated This version of the method requires a compatibility flag on brainCloud to be enabled and is only included for legacy support.
 *             Use the overloaded method which includes proper Game Center account verification.
 *             We will be removing this method in a future client release of our brainCloud libraries.
 *
 */
- (void)smartSwitchAuthenticateGameCenter:(NSString *)gameCenterId
             forceCreate:(BOOL)forceCreate
         completionBlock:(BCCompletionBlock)completionBlock
    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                cbObject:(BCCallbackObject)cbObject
__attribute__((deprecated));

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using their Game Center Id and identity verification signature.
 *
 * Service Name - authenticationV2
 * Service Operation - AUTHENTICATE
 *
 * @param gameCenterId The user's Game Center Id which can be the playerId, gamePlayerId, or teamPlayerId from the localPlayer object.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param timestamp The timestamp value returned as part of the identity verification signature fetch from Game Center.
 *                     Required for modern Game Center verification.
 * @param publicKeyUrl The publicKeyUrl value returned as part of the identity verification signature fetch from Game Center.
 *                     Required for modern Game Center verification.
 * @param signature The raw signature bytes returned as part of the identity verification signature fetch from Game Center.
 *                  Required for modern Game Center verification.
 * @param signatureLength The length of the returned identity verification signature.
 *                        Required for modern Game Center verification.
 * @param salt The raw salt bytes returned as part of the identity verification signature fetch from Game Center.
 *             Required for modern Game Center verification.
 * @param saltLength The length of the returned identity verification salt.
 *                   Required for modern Game Center verification.
 * @param teamPlayerId Optional for Game Center verification; only required when gameCenterId is set to a value other than teamPlayerId
 *                     (e.g. playerId), so that brainCloud can still associate the user with their team-scoped identity.
 * @param completionBlock Block to call on return of successful server response.
 * @param errorCompletionBlock Block to call on return of unsuccessful server response.
 * @param cbObject User object sent to the completion blocks.
 *
 * @returns Performs the success callback on success, failure callback on failure.
 *
 */
- (void)smartSwitchAuthenticateGameCenter:(NSString *)gameCenterId
             forceCreate:(BOOL)forceCreate
               timestamp:(uint64_t)timestamp
            publicKeyUrl:(NSURL *)publicKeyUrl
               signature:(NSData *)signature
                    salt:(NSData *)salt
            teamPlayerId:(NSString *)teamPlayerId
         completionBlock:(BCCompletionBlock)completionBlock
    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using a google userid(email address) and google authentication token.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_userid  String representation of google+ userid (email)
 * @param in_token  The authentication token derived via the google apis.
 * @param in_forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 * @returns   performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateGoogle:(NSString *)userId
                                token:(NSString *)token
                          forceCreate:(BOOL)forceCreate
                      completionBlock:(BCCompletionBlock)completionBlock
                 errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                             cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 *Authenticate the user using a google openId
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param googleUserAccountEmail  The email associated with the google user
 * @param idToken  The account idToken. Gotten with calls like requestIdToken
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns   performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateGoogleOpenId:(NSString *)googleUserAccountEmail
                                token:(NSString *)idToken
                          forceCreate:(BOOL)forceCreate
                      completionBlock:(BCCompletionBlock)completionBlock
                 errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                             cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using their Apple account and identityToken.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param appleUserId String of the apple accounts user Id OR email
 * @param identityToken The identityToken confirming users identity
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns Performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateApple:(NSString *)appleUserId
                       identityToken:(NSString *)identityToken
                         forceCreate:(BOOL)forceCreate
                     completionBlock:(BCCompletionBlock)completionBlock
                errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                            cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using an epicAccountId and their authIdToken.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param epicAccountId LocalUserId retrieved from the EOS AuthInterface's Login method.
 * @param authIdToken IdToken string from the EOS AuthInterface's CopyIdToken method.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * @returns Performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateEpicGames:(NSString *)epicAccountId
                             authIdToken:(NSString *)authIdToken
                             forceCreate:(BOOL)forceCreate
                         completionBlock:(BCCompletionBlock)completionBlock
                    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                                cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using a steam userid and session ticket (without any validation on the userid).
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_userid  String representation of 64 bit steam id
 * @param in_sessionticket  The session ticket of the user (hex encoded)
 * @param in_forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 * @returns   performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateSteam:(NSString *)userId
                       sessionTicket:(NSString *)sessionticket
                         forceCreate:(BOOL)forceCreate
                     completionBlock:(BCCompletionBlock)completionBlock
                errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                            cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user for Ultra.
 *
 * Service Name - Authenticate
 * Server Operation - Authenticate
 *
 * @param ultraUsername it's what the user uses to log into the Ultra endpoint initially
 * @param ultraIdToken The "id_token" taken from Ultra's JWT.
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)smartSwitchAuthenticateUltra:(NSString *)ultraUsername
                        ultraIdToken:(NSString *)ultraIdToken
                         forceCreate:(BOOL)forceCreate
                     completionBlock:(BCCompletionBlock)completionBlock
                errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                            cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using a Twitter userid, authentication token, and secret from Twitter.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_userid  String representation of Twitter userid
 * @param in_token  The authentication token derived via the Twitter apis.
 * @param in_secret  The secret given when attempting to link with Twitter
 * @param in_forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 * @returns   performs the in_success callback on success, in_failure callback on failure
 *
 */
- (void)smartSwitchAuthenticateTwitter:(NSString *)userId
                                 token:(NSString *)token
                                secret:(NSString *)secret
                           forceCreate:(BOOL)forceCreate
                       completionBlock:(BCCompletionBlock)cb
                  errorCompletionBlock:(BCErrorCompletionBlock)ecb
                              cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * A generic Authenticate method that translates to the same as calling a specific one, except it takes an extraJson
 * that will be passed along to pre- or post- hooks.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param authenticationType Universal, Email, Facebook, etc
 * @param ids Auth IDs structure
 * @param forceCreate Should a new profile be created for this user if the account does not exist?
 * @param extraJson Additional to piggyback along with the call, to be picked up by pre- or post- hooks.
 *                  Leave empty string for no extraJson.
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)smartSwitchAuthenticateAdvanced:(AuthenticationTypeObjc *)authenticationType
                      authenticationIds:(AuthenticationIdsObjc *)authenticationIds
                            forceCreate:(BOOL)forceCreate
                              extraJson:(NSString *)extraJson
                        completionBlock:(BCCompletionBlock)completionBlock
                   errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                               cbObject:(BCCallbackObject)cbObject;

/**
 * Smart Switch Authenticate will logout of the current profile, and switch to the new authentication type.
 * In event the current session was previously an anonymous account, the smart switch will delete that profile.
 * Use this function to keep a clean designflow from anonymous to signed profiles
 *
 * Authenticate the user using a userid and password (without any validation on the userid).
 * Similar to AuthenticateEmailPassword - except that that method has additional features to
 * allow for e-mail validation, password resets, etc.
 *
 * Service Name - Authenticate
 * Service Operation - Authenticate
 *
 * @param in_email  The e-mail address of the user
 * @param in_password  The password of the user
 * @param in_forceCreate Should a new profile be created for this user if the account does not exist?
 * @param in_callback The method to be invoked when the server response is received
 *
 */
- (void)smartSwitchAuthenticateUniversal:(NSString *)userid
                                password:(NSString *)password
                             forceCreate:(BOOL)forceCreate
                         completionBlock:(BCCompletionBlock)completionBlock
                    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                                cbObject:(BCCallbackObject)cbObject;

/**
 * Logs user out of server. optional: forget user profile Id
 *
 * Service Name - PlayerState
 * Service Operation - Logout
 *
 * @param forgetUser true to reset profile Id
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 */
- (void)logout:(BOOL)forgetUser
 withCompletionBlock:(BCCompletionBlock)completionBlock
errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
            cbObject:(BCCallbackObject)cbObject;

/**
 * Reset Email password - Sends a password reset email to the specified address
 *
 * Service Name - Authenticate
 * Operation - ResetEmailPassword
 *
 * @param externalId The email address to send the reset email to.
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 */
- (void)resetEmailPassword:(NSString *)email
       withCompletionBlock:(BCCompletionBlock)completionBlock
      errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                  cbObject:(BCCallbackObject)cbObject;

/**
 * Reset Email password with service parameters - Sends a password reset email to the specified address
 *
 * Service Name - Authenticate
 * Operation - ResetEmailPasswordAdvanced
 *
 * @param appId the application Id
 * @param externalId The email address to send the reset email to.
 * @param serviceParams parameters to send to the email service. See the doc for
 * a full list http:/getbraincloud.com/apidocs/apiref/#capi-mail
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 */
- (void)resetEmailPasswordAdvanced:(NSString *)email
                     serviceParams:(NSString *)serviceParams
               withCompletionBlock:(BCCompletionBlock)completionBlock
              errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                          cbObject:(BCCallbackObject)cbObject;

/**
 * Reset Email password with Expiry - Sends a password reset email to the specified address
 *
 * Service Name - Authenticate
 * Operation - ResetEmailPasswordWithExpiry
 *
 * @param externalId The email address to send the reset email to.
 * @param tokenTtlInMinutes the tokery value
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 */
- (void)resetEmailPasswordWithExpiry:(NSString *)email
         tokenTtlInMinutes:(int)tokenTtlInMinutes
       withCompletionBlock:(BCCompletionBlock)completionBlock
      errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                  cbObject:(BCCallbackObject)cbObject;

/**
 * Reset Email password with service parameters - Sends a password reset email to the specified address
 *
 * Service Name - Authenticate
 * Operation - ResetEmailPasswordAdvancedWithExpiry
 *
 * @param appId the application Id
 * @param externalId The email address to send the reset email to.
 * @param serviceParams parameters to send to the email service. See the doc for
 *                      a full list http:/getbraincloud.com/apidocs/apiref/#capi-mail
 * @param tokenTtlInMinutes the tokery value
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 */
- (void)resetEmailPasswordAdvancedWithExpiry:(NSString *)email
                     serviceParams:(NSString *)serviceParams
                 tokenTtlInMinutes:(int)tokenTtlInMinutes
               withCompletionBlock:(BCCompletionBlock)completionBlock
              errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                          cbObject:(BCCallbackObject)cbObject;

/**
 * Reset UniversalId password
 *
 * Service Name - Authenticate
 * Operation - ResetUniversalIdPassword
 *
 * @param universalId The email address to send the reset email to.
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)resetUniversalIdPassword:(NSString *)universalId
             withCompletionBlock:(BCCompletionBlock)completionBlock
            errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                        cbObject:(BCCallbackObject)cbObject;

/**
 * Reset UniversalId password with template options
 *
 * Service Name - Authenticate
 * Operation - ResetUniversalIdPasswordAdvanced
 *
 * @param appId the application Id
 * @param universalId The universalId who's password you want to change.
 * @param serviceParams parameters to send to the email service. See the doc for
 * a full list http:/getbraincloud.com/apidocs/apiref/#capi-mail
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 */
- (void)resetUniversalIdPasswordAdvanced:(NSString *)universalId
                           serviceParams:(NSString *)serviceParams
                     withCompletionBlock:(BCCompletionBlock)completionBlock
                    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                                cbObject:(BCCallbackObject)cbObject;
/**
 * Reset UniversalId password
 *
 * Service Name - Authenticate
 * Operation - ResetUniversalIdPassword
 *
 * @param universalId The email address to send the reset email to.
 * @param tokenTtlInMinutes the tokery value
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)resetUniversalIdPasswordWithExpiry:(NSString *)universalId
               tokenTtlInMinutes:(int)tokenTtlInMinutes
             withCompletionBlock:(BCCompletionBlock)completionBlock
            errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                        cbObject:(BCCallbackObject)cbObject;

/**
 * Reset UniversalId password with template options
 *
 * Service Name - Authenticate
 * Operation - ResetUniversalIdPasswordAdvanced
 *
 * @param appId the application Id
 * @param universalId The universalId who's password you want to change.
 * @param serviceParams parameters to send to the email service. See the doc for
 * a full list http:/getbraincloud.com/apidocs/apiref/#capi-mail
 * @param tokenTtlInMinutes the tokery value
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 * Note the follow error reason codes:
 * SECURITY_ERROR (40209) - If the email address cannot be found.
 * 
 */
- (void)resetUniversalIdPasswordAdvancedWithExpiry:(NSString *)universalId
                           serviceParams:(NSString *)serviceParams
                       tokenTtlInMinutes:(int)tokenTtlInMinutes
                     withCompletionBlock:(BCCompletionBlock)completionBlock
                    errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
                                cbObject:(BCCallbackObject)cbObject;

/**
 * Returns true if reconnect is possible
 */
-(Boolean)canReconnect;

/**
 * Clears Profile Id and Anonymous Id and deletes data entry on device
 * Use Logout
 *
 * NOTE: If this is called when AnonymousAuthentication is used, the portal user cannot be reconnected or recovered!
 */
-(void)clearIds;

/**
 * Resets the profile id to empty string AND clear in client authentication
 */
-(void)resetStoredProfileId;

/**
 * Resets the anonymous id to empty string AND clear in client authentication
 */
-(void)resetStoredAnonymousId;


/**
 * Re-authenticates the user with brainCloud
 *
 * @param completionBlock Block to call on return of successful server response
 * @param errorCompletionBlock Block to call on return of unsuccessful server response
 * @param cbObject User object sent to the completion blocks
 *
 */
- (void)reconnect:(BCCompletionBlock)completionBlock
errorCompletionBlock:(BCErrorCompletionBlock)errorCompletionBlock
         cbObject:(BCCallbackObject)cbObject;

/**
 * Run callbacks, to be called once per frame from your main thread
 */
- (void)runCallbacks;

@property(readonly) BrainCloudScript *scriptService;
@property(readonly) BrainCloudPushNotification *pushNotificationService;
@property(readonly) BrainCloudPlayerState *playerStateService;
@property(readonly) BrainCloudPlayerStatistics *playerStatisticsService;
@property(readonly) BrainCloudGlobalStatistics *globalStatisticsService;
@property(readonly) BrainCloudEntity *entityService;
@property(readonly) BrainCloudGlobalEntity *globalEntityService;
@property(readonly) BrainCloudLeaderboard *leaderboardService;
@property(readonly) BrainCloudGlobalApp *globalAppService;
@property(readonly) BrainCloudFriend *friendService;
@property(readonly) BrainCloudMail *mailService;
@property(readonly) BrainCloudMessaging *messagingService;
@property(readonly) BrainCloudLobby *lobbyService;
@property(readonly) BrainCloudChat *chatService;
@property(readonly) BrainCloudMatchMaking *matchMakingService;
@property(readonly) BrainCloudAsyncMatch *asyncMatchService;
@property(readonly) BrainCloudOneWayMatch *oneWayMatchService;
@property(readonly) BrainCloudPlaybackStream *playbackStreamService;
@property(readonly) BrainCloudGamification *gamificationService;
@property(readonly) BrainCloudEvent *eventService;
@property(readonly) BrainCloudPlayerStatisticsEvent *playerStatisticsEventService;
@property(readonly) BrainCloudTime *timeService;
@property(readonly) BrainCloudTournament *tournamentService;
@property(readonly) BrainCloudCustomEntity *customEntityService;
@property(readonly) BrainCloudCustomEntity *blockchainService;
@property(readonly) BrainCloudUserItems *userItemsService;
@property(readonly) BrainCloudUserItems *itemCatalogService;
@property(readonly) BrainCloudPresence *presenceService;
@property(readonly) BrainCloudVirtualCurrency *virtualCurrencyService;
@property(readonly) BrainCloudAppStore *appStoreService;
@property(readonly) BrainCloudS3Handling *s3HandlingService;
@property(readonly) BrainCloudIdentity *identityService;
@property(readonly) BrainCloudRedemptionCode *redemptionCodeService;
@property(readonly) BrainCloudDataStream *dataStreamService;
@property(readonly) BrainCloudProfanity *profanityService;
@property(readonly) BrainCloudFile *fileService;
@property(readonly) BrainCloudGlobalFile *globalFileService;
@property(readonly) BrainCloudGroup *groupService;

typedef void (^BCSmartSwitchCompletionBlock)(void);


@end
#pragma clang diagnostic pop

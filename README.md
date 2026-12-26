# Nitro DAW: step 0 (tone test)

## Test on Windows 10
1. Install Visual Studio 2022 Community with "Desktop development with C++", plus CMake and Git.
2. In this folder run:

       cmake -B build
       cmake --build build --config Release

3. Run build\NitroDAW_artefacts\Release\NitroDAW.exe and press Play tone.

## Put it on the iPhone
1. Create a GitHub repository and upload this folder, including the hidden `.github` folder.
   GitHub Desktop is the easiest way.
2. Open the repository's Actions tab, wait for "iOS build", download NitroDAW-ipa and unzip it.
3. Install iTunes (from apple.com) and Sideloadly. Connect the phone by USB and tap Trust.
4. Drag the .ipa into Sideloadly, sign in with your Apple ID and press Start.
5. On the phone: Settings > Privacy & Security > Developer Mode (turn on), then
   Settings > General > VPN & Device Management (trust your Apple ID).

Never put your Apple ID or password in the repository.
Free signing lasts 7 days; repeat step 4 to renew.
JUCE has its own licence terms: read them before sharing the app.

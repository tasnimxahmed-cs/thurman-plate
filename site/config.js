// Download URLs - point at GitHub Release assets when you publish.
// Windows zip from scripts/package-release.ps1
// macOS zip from Actions "Build macOS" / scripts/package-macos.sh

window.THURMAN_DOWNLOAD_WIN_URL = "https://github.com/tasnimxahmed-cs/thurman-plate/releases/download/v1.0.0/ThurmanPlate-1.0.0-Win-VST3.zip";
window.THURMAN_DOWNLOAD_WIN_LABEL = "ThurmanPlate-1.0.0-Win-VST3.zip";

window.THURMAN_DOWNLOAD_MAC_URL = "https://github.com/tasnimxahmed-cs/thurman-plate/releases/download/v1.0.0/ThurmanPlate-1.0.0-macOS-AU-VST3.zip";
window.THURMAN_DOWNLOAD_MAC_LABEL = "ThurmanPlate-1.0.0-macOS.zip";

// Legacy single-button fallback (defaults to Windows)
window.THURMAN_DOWNLOAD_URL = window.THURMAN_DOWNLOAD_WIN_URL;
window.THURMAN_DOWNLOAD_LABEL = window.THURMAN_DOWNLOAD_WIN_LABEL;

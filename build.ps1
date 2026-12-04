# Builds the NightHawk Robotics (NHK) board package for Arduino Boards Manager.
#   powershell -ExecutionPolicy Bypass -File build.ps1                                   (GitHub URLs)
#   powershell -ExecutionPolicy Bypass -File build.ps1 -BaseUrl http://localhost:8000    (local test, with serve.ps1)
# Output: dist\nhk-esp32-<version>.zip and dist\package_nhk_index.json - then commit and push.
param(
  [string]$BaseUrl = "https://raw.githubusercontent.com/Karibura-Cyber/nhk-arduino-board/main/dist"
)
$Website = "https://github.com/Karibura-Cyber/nhk-arduino-board"
$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem

$root     = $PSScriptRoot
$platform = Join-Path $root "nhk\esp32"
$libSrc   = Join-Path $root "..\vitas32"
$dist     = Join-Path $root "dist"

# version comes from platform.txt
$version = ((Get-Content (Join-Path $platform "platform.txt")) | Where-Object { $_ -match '^version=' }) -replace '^version=', ''
$name    = "nhk-esp32-$version"
$zipPath = Join-Path $dist "$name.zip"

# 1. refresh the bundled vitas32 library from the project copy (..\vitas32), if it is there
$libDst = Join-Path $platform "libraries\vitas32"
if (Test-Path $libSrc) {
  if (Test-Path $libDst) { Remove-Item -Recurse -Force $libDst }
  New-Item -ItemType Directory -Force (Join-Path $platform "libraries") | Out-Null
  Copy-Item -Recurse $libSrc $libDst
} else {
  Write-Host "..\vitas32 not found: using the library already in nhk\esp32\libraries\vitas32"
}

# 2. zip with a single top-level folder and forward-slash entry names
New-Item -ItemType Directory -Force $dist | Out-Null
if (Test-Path $zipPath) { Remove-Item -Force $zipPath }
$platformFull = (Resolve-Path $platform).Path
$zip = [System.IO.Compression.ZipFile]::Open($zipPath, 'Create')
try {
  Get-ChildItem -Recurse -File $platformFull | ForEach-Object {
    $rel = $_.FullName.Substring($platformFull.Length + 1) -replace '\\', '/'
    [void][System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, $_.FullName, "$name/$rel")
  }
} finally { $zip.Dispose() }

# 3. checksum + size
$sha  = (Get-FileHash -Algorithm SHA256 $zipPath).Hash.ToLower()
$size = (Get-Item $zipPath).Length

if ($BaseUrl -eq "") {
  $url = "file:///" + (((Resolve-Path $zipPath).Path) -replace '\\', '/')
} else {
  $url = $BaseUrl.TrimEnd('/') + "/$name.zip"
}

# 4. package index
$index = [ordered]@{
  packages = @(
    [ordered]@{
      name       = "nhk"
      maintainer = "NightHawk Robotics (NHK)"
      websiteURL = $Website
      help       = [ordered]@{ online = $Website }
      platforms  = @(
        [ordered]@{
          name             = "NightHawk Robotics (NHK) Boards"
          architecture     = "esp32"
          version          = $version
          category         = "ESP32"
          help             = [ordered]@{ online = $Website }
          url              = $url
          archiveFileName  = "$name.zip"
          checksum         = "SHA-256:$sha"
          size             = "$size"
          boards           = @( [ordered]@{ name = "Vitas32" } )
          toolsDependencies = @()
        }
      )
      tools = @()
    }
  )
}
$json = $index | ConvertTo-Json -Depth 10
[System.IO.File]::WriteAllText((Join-Path $dist "package_nhk_index.json"), $json, (New-Object System.Text.UTF8Encoding($false)))

Write-Host "Built $zipPath ($size bytes)"
Write-Host "Index: $(Join-Path $dist 'package_nhk_index.json')"
Write-Host "URL in index: $url"

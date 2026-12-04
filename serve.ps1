# Serves the dist\ folder at http://localhost:8000 so Arduino Boards Manager can download the package.
# Keep this window open while installing/updating the board in Arduino IDE, then press Ctrl+C.
$dist = Join-Path $PSScriptRoot "dist"
Write-Host "Serving $dist at http://localhost:8000  (Ctrl+C to stop)"
Write-Host "Boards Manager URL: http://localhost:8000/package_nhk_index.json"
python -m http.server 8000 --bind 127.0.0.1 --directory "$dist"

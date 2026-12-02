# CI only: starts Raumklang.exe in screenshot mode (RAUMKLANG_SCREENSHOTS) and also takes
# pictures of the whole desktop, so the window frame and title bar can be checked too.
param([string]$Exe, [string]$Out)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force -Path $Out | Out-Null
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
function Save-Desktop([string]$name) {
    $b = [System.Windows.Forms.SystemInformation]::VirtualScreen
    $bmp = New-Object System.Drawing.Bitmap $b.Width, $b.Height
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.CopyFromScreen($b.Left, $b.Top, 0, 0, $bmp.Size)
    $bmp.Save((Join-Path $Out "$name.png"), [System.Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose(); $bmp.Dispose()
}
$env:RAUMKLANG_SCREENSHOTS = (Resolve-Path $Out).Path
$p = Start-Process -FilePath $Exe -PassThru
Start-Sleep -Seconds 4
try { Save-Desktop "00-desktop-einfuehrung" } catch { Write-Host "Desktop capture failed: $_" }
Start-Sleep -Seconds 9
try { Save-Desktop "00-desktop-demo" } catch { Write-Host "Desktop capture failed: $_" }
if (-not $p.WaitForExit(60000)) { Write-Host "Raumklang did not quit, stopping it"; $p.Kill() }
Get-ChildItem $Out | Format-Table Name, Length

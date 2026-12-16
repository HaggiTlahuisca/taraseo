$ErrorActionPreference = 'Stop'
$url64 = 'https://github.com/HaggiTlahuisca/taraseo/releases/download/v1.0.0/Taraseo-1.0.0-x64.msi'
$packageArgs = @{
  packageName    = $env:ChocolateyPackageName
  fileType       = 'msi'
  url64bit       = $url64
  softwareName   = 'Taraseo*'
  checksum64     = 'EE7DBC31C2FF473F9EF23551AB1EDCEC00F4CE2A45B03937EA60200C06B96545'
  checksumType64 = 'sha256'
  silentArgs     = '/qn /norestart'
  validExitCodes = @(0, 3010, 1641)
}
Install-ChocolateyPackage @packageArgs

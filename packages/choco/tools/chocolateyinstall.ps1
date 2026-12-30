$ErrorActionPreference = 'Stop'
$url64 = 'https://github.com/HaggiTlahuisca/taraseo/releases/download/v1.0.0/Taraseo-1.0.0-x64.msi'
$packageArgs = @{
  packageName    = $env:ChocolateyPackageName
  fileType       = 'msi'
  url64bit       = $url64
  softwareName   = 'Taraseo*'
  checksum64     = '5B9C9B317656921ABD9CC4AD7F326706482866D68A472F8205D68370589371FB'
  checksumType64 = 'sha256'
  silentArgs     = '/qn /norestart'
  validExitCodes = @(0, 3010, 1641)
}
Install-ChocolateyPackage @packageArgs

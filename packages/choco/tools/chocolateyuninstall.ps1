$ErrorActionPreference = 'Stop'
$packageArgs = @{
  packageName    = $env:ChocolateyPackageName
  softwareName   = 'Taraseo*'
  fileType       = 'msi'
  silentArgs     = '/qn /norestart'
  validExitCodes = @(0, 3010, 1605, 1614, 1641)
}

[array]$key = Get-UninstallRegistryKey -SoftwareName $packageArgs['softwareName']

if ($key.Count -eq 1) {
  $key | ForEach-Object {
    $packageArgs['silentArgs'] = "$($_.PSChildName) $($packageArgs['silentArgs'])"
    $packageArgs['file'] = ''
    Uninstall-ChocolateyPackage @packageArgs
  }
} elseif ($key.Count -eq 0) {
  Write-Warning "$($packageArgs['packageName']) ya se desinstaló por otros medios."
} elseif ($key.Count -gt 1) {
  Write-Warning "Se encontraron $($key.Count) coincidencias."
  Write-Warning 'Para evitar pérdida accidental de datos, no se desinstalará ningún programa.'
  Write-Warning 'Avise al mantenedor del paquete que se encontraron estas claves:'
  $key | ForEach-Object { Write-Warning "- $($_.DisplayName)" }
}

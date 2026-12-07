param([string]$UV4 = 'C:\Keil_v5\UV4\UV4.exe')

$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    if (!(Test-Path -LiteralPath $UV4)) {
        throw "Cannot find UV4.exe at $UV4. Use -UV4 to specify its path."
    }
    $null = New-Item -ItemType Directory -Path Objects, Listings -Force
    $build = Start-Process -FilePath $UV4 -WorkingDirectory $PSScriptRoot -ArgumentList '-r StepMotor.uvproj -j0 -o"Build.log"' -PassThru
    if (!$build.WaitForExit(30000)) { throw 'Keil build timed out.' }
    Get-Content Build.log
    if ($build.ExitCode -gt 1 -or !(Test-Path -LiteralPath 'Objects\StepMotor.hex')) {
        throw "Build failed, exit code $($build.ExitCode)."
    }

    # Run the auto-exiting test with a disposable copy of the project settings.
    Copy-Item StepMotor.uvproj StepMotorSim.uvproj -Force
    $option = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'StepMotor.uvopt'))
    $option = $option -creplace '<sIfile>[^<]*</sIfile>', '<sIfile>.\Simulate.ini</sIfile>'
    [IO.File]::WriteAllText((Join-Path $PSScriptRoot 'StepMotorSim.uvopt'), $option, [Text.UTF8Encoding]::new($false))
    if (Test-Path -LiteralPath Simulate.log) { Remove-Item -LiteralPath Simulate.log }
    $sim = Start-Process -FilePath $UV4 -WorkingDirectory $PSScriptRoot -ArgumentList '-d StepMotorSim.uvproj -j0' -PassThru
    if (!$sim.WaitForExit(30000)) { throw 'Keil debug simulation timed out.' }
    if ($sim.ExitCode -ne 0 -or !(Select-String -LiteralPath Simulate.log -Pattern '^END,4350000,FF$')) {
        throw 'The debug simulation did not finish with all phase outputs inactive.'
    }
    Copy-Item Build.log, Simulate.log -Destination Verification -Force
    Get-Content Simulate.log -Tail 8
} finally {
    Pop-Location
}

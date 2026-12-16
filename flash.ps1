$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$elf  = Join-Path $root 'build\interface_board.elf'
$cfg  = Join-Path $root 'cmsis-dap.cfg'

if (-not (Test-Path $elf)) {
    Write-Host '[flash] build\interface_board.elf not found.'
    Write-Host '[flash] run: cmake --preset default; cmake --build --preset default'
    exit 1
}

$elfTcl = $elf -replace '\\', '/'
openocd -f $cfg -c "program $elfTcl verify reset exit"
exit $LASTEXITCODE

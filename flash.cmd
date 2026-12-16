@echo off
setlocal
set "ROOT=%~dp0"
set "ROOT=%ROOT:\=/%"
set "ELF=%ROOT%build/interface_board.elf"

if not exist "%ROOT%build/interface_board.elf" (
    echo [flash] build/interface_board.elf not found.
    echo [flash] run: cmake --preset default ^&^& cmake --build --preset default
    exit /b 1
)

openocd -f "%ROOT%cmsis-dap.cfg" -c "program %ELF% verify reset exit"

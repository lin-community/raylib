# Build the optional Windows x64 Raylib runtime with its embedded GLFW backend.
[CmdletBinding()]
param(
    [string]$OutDir,
    [string]$CacheDir,
    [switch]$Force
)

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
if (!$CacheDir) { $CacheDir = Join-Path $PSScriptRoot '../.lin/native' }
$release = 'raylib-5.5'
$archiveHash = '00E8A7C85F7A5221E56EE8E4E1C6642B773EAE73D29379A91C8AC5149E803F42'
$test = Join-Path $PSScriptRoot 'tests/win32_poll.c'
$cache = (New-Item -ItemType Directory -Path $CacheDir -Force).FullName
$runtime = (New-Item -ItemType Directory -Path "$cache/win64" -Force).FullName
$archive = Join-Path $cache 'raylib-src-5.5.zip'
$source = Join-Path $cache "$release/src"
$files = @('raylib.dll', 'RAYLIB-LICENSE.txt', 'GLFW-LICENSE.txt')
$stamp = Join-Path $cache 'win64.sha256'

function Get-RuntimeFingerprint {
    # Include the patch, compiler flags, test and every distributed file.
    $paths = @($PSCommandPath, $test) + @($files | ForEach-Object { Join-Path $runtime $_ })
    foreach ($path in $paths) {
        if (!(Test-Path -LiteralPath $path -PathType Leaf)) { return '' }
    }
    return ((Get-FileHash -LiteralPath $paths -Algorithm SHA256).Hash -join ' ')
}

$fingerprint = Get-RuntimeFingerprint
if ($Force -or !$fingerprint -or !(Test-Path -LiteralPath $stamp) -or
    [IO.File]::ReadAllText($stamp) -ne $fingerprint) {
    $compiler = (Get-Command gcc.exe -ErrorAction Stop).Source
    if ((& $compiler -dumpmachine) -ne 'x86_64-w64-mingw32') {
        throw 'Use an x64 MinGW-w64 gcc on PATH'
    }
    if (!(Test-Path -LiteralPath $archive)) {
        $url = 'https://codeload.github.com/raysan5/raylib/zip/refs/tags/5.5'
        Invoke-WebRequest -Uri $url -OutFile "$archive.part" -UseBasicParsing -TimeoutSec 120
        if ((Get-FileHash -LiteralPath "$archive.part").Hash -ne $archiveHash) {
            throw "Raylib download checksum mismatch: $archive.part"
        }
        Move-Item -LiteralPath "$archive.part" -Destination $archive
    } elseif ((Get-FileHash -LiteralPath $archive).Hash -ne $archiveHash) {
        throw "Raylib source checksum mismatch: $archive"
    }
    tar.exe -xf $archive -C $cache "$release/src" "$release/LICENSE"
    if ($LASTEXITCODE -ne 0) { throw 'Cannot extract Raylib sources' }

    # Only change the modifier-key workaround in _glfwPollEventsWin32.
    # The window procedure's GetPropW call is intentionally left alone.
    $file = Join-Path $source 'external/glfw/src/win32_window.c'
    $original = [IO.File]::ReadAllText($file)
    $pattern = '(handle = GetActiveWindow\(\);\s+if \(handle\)\s+\{\s+)window = GetPropW\(handle, L"GLFW"\);'
    if ([regex]::Matches($original, $pattern).Count -ne 1) { throw 'Unexpected GLFW source version' }
    $lookup = @'
// lin-community/raylib: only inspect windows owned by this GLFW instance.
        window = _glfw.windowListHead;
        while (window && window->win32.handle != handle)
            window = window->next;
'@
    $fixed = $original -replace $pattern, ('$1' + $lookup)
    [IO.File]::WriteAllText($file, $fixed, [Text.UTF8Encoding]::new($false))

    Push-Location -LiteralPath $source
    try {
        $common = @('-std=c99', '-static-libgcc', '-Iexternal/glfw/include')
        $libs = @('-lopengl32', '-lgdi32', '-lwinmm', '-lshell32')
        & $compiler @common -I. $test @libs -o "$cache/win32_poll.exe"
        if ($LASTEXITCODE -ne 0) { throw 'Cannot compile GLFW event polling test' }
        & "$cache/win32_poll.exe"
        if ($LASTEXITCODE -ne 0) { throw 'GLFW event polling regression' }

        $flags = @('-O2', '-shared', '-fno-strict-aliasing', '-DBUILD_LIBTYPE_SHARED',
                   '-DPLATFORM_DESKTOP_GLFW', '-DGRAPHICS_API_OPENGL_33',
                   '-Wl,--no-insert-timestamp', '-s')
        $units = @('rcore.c', 'rglfw.c', 'rshapes.c', 'rtextures.c', 'rtext.c', 'rmodels.c', 'utils.c', 'raudio.c')
        # MinGW derives the preferred image base from the linker's output path.
        # Keep it relative so different cache locations produce the same DLL.
        & $compiler @common @flags @units @libs -o raylib.dll
        if ($LASTEXITCODE -ne 0) { throw 'Raylib build failed' }
        Move-Item -LiteralPath 'raylib.dll' -Destination "$runtime/raylib.dll" -Force
    } finally {
        Pop-Location
    }
    Copy-Item -LiteralPath "$cache/$release/LICENSE" -Destination "$runtime/RAYLIB-LICENSE.txt" -Force
    Copy-Item -LiteralPath "$source/external/glfw/LICENSE.md" -Destination "$runtime/GLFW-LICENSE.txt" -Force
    [IO.File]::WriteAllText($stamp, (Get-RuntimeFingerprint))
}

if ($OutDir) {
    $out = (New-Item -ItemType Directory -Path $OutDir -Force).FullName
    if ($out -ne $runtime) {
        foreach ($name in $files) {
            Copy-Item -LiteralPath "$runtime/$name" -Destination $out -Force
        }
    }
} else {
    $out = $runtime
}
Write-Host "Raylib 5.5 (Windows x64): $out\raylib.dll"

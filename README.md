# srt-fix
srtFix is a small command‑line utility written in C++ that adjusts the timing of SubRip (`*.srt`) 

## Overview
`srtFix` is a small command‑line utility written in C++ that adjusts the timing of SubRip (`*.srt`) subtitle files to match a video segment whose start‑ and end‑times differ from the original source.  It is invoked as:
```
srtFix <subtitle‑file> <new‑start‑time> <new‑end‑time>
```
and produces a new file `outfile.srt` with corrected timestamps.

## Build
Build using CMake
```
cmake -S . -B build
```

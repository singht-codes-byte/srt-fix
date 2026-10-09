set(PROJECT_SOURCES
    src/main.cpp

    src/srtDialog.cpp
    src/srtFile.cpp
    src/srtTime.cpp
)
source_group("Source Files"    FILES        ${PROJECT_SOURCES})

set(PROJECT_HEADERS
    src/srtDialog.h
    src/srtFile.h
    src/srtTime.h
)
source_group("Header Files"    FILES        ${PROJECT_HEADERS})

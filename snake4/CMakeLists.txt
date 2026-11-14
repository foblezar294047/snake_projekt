# CMakeList.txt: Projekt CMake pro snake4, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (snake4 "snake4.cpp" "snake4.h" "logika.h"  "logika.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET snake4 PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.

# CMakeList.txt: Projekt CMake pro snake5, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (snake5 "snake5.cpp" "snake5.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET snake5 PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.

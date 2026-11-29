# CMakeList.txt: Projekt CMake pro snake_final, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (snake_final "snake_final.cpp" "snake_final.h" "logika.h" "logika.cpp" "zebricek.h" "zebricek.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET snake_final PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.

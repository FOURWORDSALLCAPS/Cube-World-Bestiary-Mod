cmake_minimum_required(VERSION 3.8)
project(BestiaryMod)
add_subdirectory(CWSDK)
add_library(BestiaryMod-v0.1.0 SHARED
"main.cpp"
"src/mod.cpp"
"src/catalog/bait_catalog.cpp"
"src/systems/bestiary_system.cpp"
"src/ui/bait_tooltip.cpp"
"src/ui/creature_preview.cpp")
target_link_libraries(BestiaryMod-v0.1.0 LINK_PUBLIC CWSDK)

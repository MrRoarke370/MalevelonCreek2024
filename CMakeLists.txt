cmake_minimum_required(VERSION 3.25)
project(malevelon_creek_2024 VERSION 2.1.0 LANGUAGES C)
include(../../app/sdk/cmake/HellForgeMod.cmake)

hellforge_add_mod(malevelon_creek_2024
    src/main.c
    src/creek_roster.c
    src/creek_director.c
    src/creek_damage.c
    src/creek_missions.c
    src/creek_arsenal.c
    src/creek_weapons.c
)

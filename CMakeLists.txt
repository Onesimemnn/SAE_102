cmake_minimum_required(VERSION 3.10)
project(BatailleNavale C)

set(CMAKE_C_STANDARD 99)
include_directories(include)

# Exécutable du jeu solo
add_executable(bataille_navale
    src/main.c
    src/plateau.c
    src/bateau.c
    src/jeu.c
)

# Exécutable du serveur
add_executable(serveur
    src/serveur.c
)

# Exécutable du client
add_executable(client
    src/client.c
)

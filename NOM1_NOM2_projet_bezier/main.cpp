/**
 * @file main.cpp
 * @brief Programme principal : trois fenetres, une par police de caracteres.
 *
 * Utilisation : ./prog [hauteur]
 * - hauteur : hauteur d'une majuscule en pixels (entre 10 et 300, 64 par defaut).
 *
 * Pour quitter : fermer une fenetre ou appuyer sur Echap.
 */
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "AlphabetView.h"
#include "BorderedFont.h"
#include "FilledFont.h"
#include "OutlineFont.h"
#include "Sdl.h"

namespace
{
/** @brief Hauteur des lettres utilisee si l'utilisateur n'en donne pas. */
const int kDefaultHeight = 64;

/** @brief Place laissee entre deux fenetres pour la barre de titre. */
const int kWindowSpacing = 40;

/**
 * @brief Lit la hauteur des lettres sur la ligne de commande.
 * @param argc Nombre d'arguments.
 * @param argv Les arguments.
 * @return La hauteur demandee, ou la hauteur par defaut.
 * @throw std::invalid_argument si l'argument n'est pas un entier entre 10 et 300.
 */
int readHeight(int argc, char **argv)
{
    if (argc < 2)
    {
        return kDefaultHeight;
    }
    char *end = NULL;
    long value = std::strtol(argv[1], &end, 10);
    if (end == argv[1] || *end != '\0' || value < 10 || value > 300)
    {
        throw std::invalid_argument("utilisation : prog [hauteur entre 10 et 300]");
    }
    return static_cast<int>(value);
}

/**
 * @brief Ouvre les trois fenetres et attend que l'utilisateur quitte.
 * @param height Hauteur d'une majuscule, en pixels.
 */
void run(int height)
{
    OutlineFont outline;
    FilledFont filled;
    BorderedFont bordered;
    AlphabetView first(outline, height, 40, 40);
    AlphabetView second(filled, height, 40, 40 + first.windowHeight() + kWindowSpacing);
    const int thirdY = 40 + first.windowHeight() + second.windowHeight() + 2 * kWindowSpacing;
    AlphabetView third(bordered, height, 40, thirdY);
    while (Sdl::pollEvents())
    {
        first.present();
        second.present();
        third.present();
        Sdl::delay(16);
    }
}
} // namespace

/**
 * @brief Point d'entree du programme.
 * @param argc Nombre d'arguments.
 * @param argv Les arguments.
 * @return 0 si tout s'est bien passe, 1 en cas d'erreur.
 */
int main(int argc, char **argv)
{
    try
    {
        run(readHeight(argc, argv));
    }
    catch (const std::exception &error)
    {
        std::cerr << "Erreur : " << error.what() << std::endl;
        return 1;
    }
    return 0;
}

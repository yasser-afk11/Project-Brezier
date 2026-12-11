/**
 * @file Alphabet.h
 * @brief Les 26 majuscules sans serif, definies par leurs contours.
 */
#ifndef ALPHABET_H
#define ALPHABET_H

#include <string>

#include "Glyph.h"

/**
 * @brief Catalogue des glyphes des lettres majuscules de l'alphabet (A a Z).
 *
 * Les dessins sont exprimes dans une grille ou la hauteur d'une majuscule
 * vaut capHeight(). Aucune lettre n'a de serif (pas de "pieds").
 */
class Alphabet
{
public:
    /**
     * @brief Indique si un caractere est une majuscule connue.
     * @param c Le caractere.
     * @return true pour 'A' a 'Z'.
     */
    static bool contains(char c);

    /**
     * @brief Donne le glyphe d'une majuscule.
     * @param c La lettre ('A' a 'Z').
     * @return Le glyphe (reference valable pendant toute la vie du programme).
     * @throw std::out_of_range si c n'est pas une majuscule.
     */
    static const Glyph &glyph(char c);

    /**
     * @brief Donne les 26 lettres dans l'ordre : "ABC...Z".
     * @return Une chaine de 26 caracteres.
     */
    static std::string letters();

    /**
     * @brief Hauteur d'une majuscule dans la grille de dessin (ligne de base incluse).
     * @return La hauteur d'une majuscule (100).
     */
    static double capHeight() { return 100.0; }

    /**
     * @brief Hauteur totale reservee a un caractere (la queue du "Q" depasse sous la ligne de base).
     * @return La hauteur de la boite d'un caractere (120).
     */
    static double boxHeight() { return 120.0; }
};

#endif /* ALPHABET_H */

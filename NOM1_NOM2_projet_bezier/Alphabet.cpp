/**
 * @file Alphabet.cpp
 * @brief Implementation de la classe Alphabet : les dessins des 26 lettres.
 *
 * Chaque lettre est decrite par sa largeur et par un texte de commandes
 * (voir Glyph::fromPath). Le point (0, 0) est le coin haut-gauche de la lettre,
 * l'axe des y descend. Les trous (par exemple le centre du "O") sont de
 * simples contours supplementaires.
 */
#include "Alphabet.h"

#include <map>
#include <stdexcept>

namespace
{
/** @brief Description d'une lettre : son nom, sa largeur et ses contours. */
struct GlyphDefinition
{
    char letter;       /**< La lettre decrite. */
    double width;      /**< Largeur dans la grille de dessin. */
    const char *path;  /**< Contours (commandes M, L, Q, Z). */
};

/** @brief Les 26 definitions. */
const GlyphDefinition kDefinitions[] = {
    {'A', 70, "M 0 100 L 27 0 L 43 0 L 70 100 L 53 100 L 48 82 L 22 82 L 17 100 Z "
              "M 35 33 L 44 66 L 26 66 Z"},
    {'B', 60, "M 0 0 L 34 0 Q 54 0 54 22 Q 54 44 36 46 Q 60 48 60 73 Q 60 100 36 100 L 0 100 Z "
              "M 16 14 L 30 14 Q 39 14 39 26.5 Q 39 39 30 39 L 16 39 Z "
              "M 16 53 L 32 53 Q 44 53 44 69.5 Q 44 86 32 86 L 16 86 Z"},
    {'C', 58, "M 58 28 Q 58 0 32 0 Q 0 0 0 50 Q 0 100 32 100 Q 58 100 58 72 L 42 72 "
              "Q 42 86 32 86 Q 16 86 16 50 Q 16 14 32 14 Q 42 14 42 28 Z"},
    {'D', 62, "M 0 0 L 30 0 Q 62 0 62 50 Q 62 100 30 100 L 0 100 Z "
              "M 16 14 L 28 14 Q 46 14 46 50 Q 46 86 28 86 L 16 86 Z"},
    {'E', 52, "M 0 0 L 52 0 L 52 14 L 16 14 L 16 43 L 46 43 L 46 57 L 16 57 L 16 86 "
              "L 52 86 L 52 100 L 0 100 Z"},
    {'F', 50, "M 0 0 L 50 0 L 50 14 L 16 14 L 16 43 L 44 43 L 44 57 L 16 57 L 16 100 L 0 100 Z"},
    {'G', 64, "M 60 30 Q 60 0 32 0 Q 0 0 0 50 Q 0 100 32 100 Q 64 100 64 60 L 64 48 "
              "L 34 48 L 34 62 L 48 62 Q 48 86 32 86 Q 16 86 16 50 Q 16 14 32 14 Q 44 14 44 30 Z"},
    {'H', 60, "M 0 0 L 16 0 L 16 43 L 44 43 L 44 0 L 60 0 L 60 100 L 44 100 L 44 57 "
              "L 16 57 L 16 100 L 0 100 Z"},
    {'I', 16, "M 0 0 L 16 0 L 16 100 L 0 100 Z"},
    {'J', 44, "M 28 0 L 44 0 L 44 68 Q 44 100 22 100 Q 0 100 0 70 L 0 62 L 16 62 L 16 70 "
              "Q 16 86 22 86 Q 28 86 28 68 Z"},
    {'K', 62, "M 0 0 L 16 0 L 16 40 L 42 0 L 61 0 L 31 47 L 62 100 L 43 100 L 16 54 L 16 100 L 0 100 Z"},
    {'L', 46, "M 0 0 L 16 0 L 16 86 L 46 86 L 46 100 L 0 100 Z"},
    {'M', 80, "M 0 0 L 18 0 L 40 52 L 62 0 L 80 0 L 80 100 L 65 100 L 65 36 L 44 86 L 36 86 "
              "L 15 36 L 15 100 L 0 100 Z"},
    {'N', 60, "M 0 0 L 16 0 L 44 66 L 44 0 L 60 0 L 60 100 L 44 100 L 16 34 L 16 100 L 0 100 Z"},
    {'O', 66, "M 33 0 Q 66 0 66 50 Q 66 100 33 100 Q 0 100 0 50 Q 0 0 33 0 Z "
              "M 33 14 Q 50 14 50 50 Q 50 86 33 86 Q 16 86 16 50 Q 16 14 33 14 Z"},
    {'P', 56, "M 0 0 L 32 0 Q 56 0 56 26 Q 56 52 32 52 L 16 52 L 16 100 L 0 100 Z "
              "M 16 14 L 30 14 Q 40 14 40 26 Q 40 38 30 38 L 16 38 Z"},
    {'Q', 72, "M 33 0 Q 66 0 66 50 Q 66 80 54 92 L 72 108 L 60 118 L 40 98 Q 38 100 33 100 "
              "Q 0 100 0 50 Q 0 0 33 0 Z "
              "M 33 14 Q 50 14 50 50 Q 50 86 33 86 Q 16 86 16 50 Q 16 14 33 14 Z"},
    {'R', 62, "M 0 0 L 34 0 Q 58 0 58 26 Q 58 48 40 53 L 62 100 L 43 100 L 25 57 L 16 57 "
              "L 16 100 L 0 100 Z "
              "M 16 14 L 31 14 Q 42 14 42 28.5 Q 42 43 31 43 L 16 43 Z"},
    {'S', 56, "M 55.4 18.8 Q 52.4 0 28 0 Q 0.5 0 0.5 27 Q 0.5 52.1 26.5 57.4 Q 40.5 60.1 40.5 73 "
              "Q 40.5 85 28 85 Q 16.4 85 15.4 78.8 L 0.6 81.2 Q 3.6 100 28 100 Q 55.5 100 55.5 73 "
              "Q 55.5 47.9 29.5 42.6 Q 15.5 39.9 15.5 27 Q 15.5 15 28 15 Q 39.6 15 40.6 21.2 Z"},
    {'T', 62, "M 0 0 L 62 0 L 62 14 L 39 14 L 39 100 L 23 100 L 23 14 L 0 14 Z"},
    {'U', 60, "M 0 0 L 16 0 L 16 68 Q 16 86 30 86 Q 44 86 44 68 L 44 0 L 60 0 L 60 68 "
              "Q 60 100 30 100 Q 0 100 0 68 Z"},
    {'V', 66, "M 0 0 L 18 0 L 33 63 L 48 0 L 66 0 L 42 100 L 24 100 Z"},
    {'W', 97, "M 0 0 L 17 0 L 28.5 57.5 L 40 0 L 57 0 L 68.5 57.5 L 80 0 L 97 0 L 77 100 "
              "L 60 100 L 48.5 42.5 L 37 100 L 20 100 Z"},
    {'X', 66, "M 0 0 L 19 0 L 33 29.8 L 47 0 L 66 0 L 42.5 50 L 66 100 L 47 100 L 33 70.2 "
              "L 19 100 L 0 100 L 23.5 50 Z"},
    {'Y', 66, "M 0 0 L 19 0 L 33 30 L 47 0 L 66 0 L 41 54 L 41 100 L 25 100 L 25 54 Z"},
    {'Z', 56, "M 0 0 L 56 0 L 56 14 L 20 86 L 56 86 L 56 100 L 0 100 L 0 86 L 36 14 L 0 14 Z"}};

/**
 * @brief Fabrique la table lettre -> glyphe a partir des definitions.
 * @return La table complete.
 */
std::map<char, Glyph> buildTable()
{
    std::map<char, Glyph> table;
    const size_t count = sizeof(kDefinitions) / sizeof(kDefinitions[0]);
    for (size_t i = 0; i < count; ++i)
    {
        const GlyphDefinition &def = kDefinitions[i];
        table[def.letter] = Glyph::fromPath(def.width, def.path);
    }
    return table;
}
} // namespace

bool Alphabet::contains(char c)
{
    return c >= 'A' && c <= 'Z';
}

const Glyph &Alphabet::glyph(char c)
{
    static const std::map<char, Glyph> table = buildTable();
    std::map<char, Glyph>::const_iterator found = table.find(c);
    if (found == table.end())
    {
        throw std::out_of_range("caractere non pris en charge (seules les majuscules A-Z existent)");
    }
    return found->second;
}

std::string Alphabet::letters()
{
    std::string result;
    for (char c = 'A'; c <= 'Z'; ++c)
    {
        result += c;
    }
    return result;
}

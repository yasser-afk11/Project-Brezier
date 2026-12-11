/**
 * @file Font.h
 * @brief Classe de base des polices de caracteres (patron de methode).
 */
#ifndef FONT_H
#define FONT_H

#include <string>

#include "Bitmap.h"
#include "Point.h"

/**
 * @brief Une police : sait fabriquer le bitmap d'une lettre a une taille donnee.
 *
 * La methode render() fait tout ce qui est commun (agrandir le glyphe,
 * transformer les courbes en segments, creer le bitmap). Seule la maniere de
 * colorier les pixels change d'une police a l'autre : elle est confiee a la
 * methode paint(), que chaque police concrete redefinit.
 */
class Font
{
public:
    /** @brief Destructeur virtuel (la classe est faite pour etre heritee). */
    virtual ~Font() {}

    /**
     * @brief Dessine une lettre dans un nouveau bitmap (fond blanc).
     * @param c La lettre, de 'A' a 'Z'.
     * @param height Hauteur d'une majuscule en pixels (> 0).
     * @return Le bitmap de la lettre, entoure d'une petite marge blanche.
     * @throw std::out_of_range si c n'est pas une majuscule.
     * @throw std::invalid_argument si height n'est pas strictement positif.
     */
    Bitmap render(char c, int height) const;

    /**
     * @brief Donne le nom de la police (utilise comme titre de fenetre).
     * @return Le nom de la police.
     */
    virtual std::string name() const = 0;

    /**
     * @brief Marge blanche, en pixels, laissee autour de chaque lettre (elle contient la bordure rouge).
     * @return La marge, en pixels (4).
     */
    static int margin() { return 4; }

protected:
    /**
     * @brief Colorie le bitmap a partir des contours de la lettre.
     * @param bitmap Bitmap blanc a colorier.
     * @param contours Contours de la lettre, deja agrandis, en coordonnees de pixels.
     */
    virtual void paint(Bitmap &bitmap, const Polygons &contours) const = 0;
};

#endif /* FONT_H */

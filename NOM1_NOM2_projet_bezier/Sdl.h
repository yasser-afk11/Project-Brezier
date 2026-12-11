/**
 * @file Sdl.h
 * @brief Classe Sdl : une fenetre SDL3 dans laquelle on affiche des bitmaps.
 */
#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <string>

#include <SDL3/SDL.h>

#include "Bitmap.h"
#include "Color.h"

/**
 * @brief Facilite l'usage de SDL3 : une instance = une fenetre.
 *
 * La bibliotheque SDL est initialisee quand la premiere fenetre est creee
 * et fermee quand la derniere fenetre est detruite. Toutes les ressources SDL
 * sont liberees automatiquement par le destructeur.
 *
 * On dessine d'abord dans une image en memoire (un Bitmap) avec clear() et
 * draw(), puis present() envoie cette image a l'ecran.
 */
class Sdl
{
public:
    /**
     * @brief Cree une fenetre.
     * @param title Titre de la fenetre.
     * @param width Largeur de la zone d'affichage, en pixels (> 0).
     * @param height Hauteur de la zone d'affichage, en pixels (> 0).
     * @param x Abscisse du coin haut-gauche de la fenetre sur l'ecran.
     * @param y Ordonnee du coin haut-gauche de la fenetre sur l'ecran.
     * @throw std::runtime_error si SDL n'arrive pas a creer la fenetre.
     */
    Sdl(const std::string &title, int width, int height, int x, int y);

    /** @brief Detruit la fenetre et libere les ressources SDL. */
    ~Sdl();

    /** @brief Une fenetre ne se copie pas. */
    Sdl(const Sdl &) = delete;

    /** @brief Une fenetre ne se copie pas. */
    Sdl &operator=(const Sdl &) = delete;

    /**
     * @brief Donne la largeur de la zone d'affichage.
     * @return La largeur, en pixels.
     */
    int width() const { return frame_.width(); }

    /**
     * @brief Donne la hauteur de la zone d'affichage.
     * @return La hauteur, en pixels.
     */
    int height() const { return frame_.height(); }

    /**
     * @brief Efface toute l'image en memoire avec une couleur.
     * @param color Couleur de fond.
     */
    void clear(const Color &color);

    /**
     * @brief Recopie un bitmap dans l'image en memoire.
     * @param bitmap Le bitmap a afficher.
     * @param x Abscisse ou placer son coin haut-gauche.
     * @param y Ordonnee ou placer son coin haut-gauche.
     */
    void draw(const Bitmap &bitmap, int x, int y);

    /**
     * @brief Envoie l'image en memoire dans la fenetre.
     * @throw std::runtime_error en cas d'erreur SDL.
     */
    void present();

    /**
     * @brief Traite les evenements (souris, clavier, fermeture des fenetres).
     * @return false si l'utilisateur veut quitter (fermeture d'une fenetre ou touche Echap).
     */
    static bool pollEvents();

    /**
     * @brief Attend un certain temps.
     * @param milliseconds Duree de l'attente, en millisecondes.
     */
    static void delay(unsigned int milliseconds);

private:
    /**
     * @brief Initialise SDL si besoin, puis cree la fenetre, le moteur de dessin et la texture.
     * @param title Titre de la fenetre.
     * @param x Abscisse de la fenetre sur l'ecran.
     * @param y Ordonnee de la fenetre sur l'ecran.
     */
    void open(const std::string &title, int x, int y);

    /** @brief Libere tout ce qui a ete cree (peut etre appelee meme si la creation a echoue a moitie). */
    void close();

    /**
     * @brief Fabrique un message d'erreur a partir de SDL_GetError().
     * @param what Ce qui etait en train d'etre fait.
     * @return Le message complet.
     */
    static std::string errorMessage(const std::string &what);

    static int instances_;      /**< Nombre de fenetres ouvertes (pour initialiser/quitter SDL une seule fois). */
    SDL_Window *window_;        /**< Fenetre SDL. */
    SDL_Renderer *renderer_;    /**< Moteur de dessin de la fenetre. */
    SDL_Texture *texture_;      /**< Texture qui contient l'image affichee. */
    Bitmap frame_;              /**< Image en memoire, recopiee dans la texture. */
    bool changed_;              /**< true si frame_ a change depuis le dernier present(). */
    bool counted_;              /**< true si cette fenetre est comptee dans instances_. */
};

#endif /* SDL_WRAPPER_H */

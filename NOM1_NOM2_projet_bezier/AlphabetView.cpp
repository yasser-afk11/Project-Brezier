/**
 * @file AlphabetView.cpp
 * @brief Implementation de la classe AlphabetView.
 */
#include "AlphabetView.h"

#include "Alphabet.h"

AlphabetView::AlphabetView(const Font &font, int letterHeight, int x, int y)
{
    std::vector<Bitmap> letters = renderLetters(font, letterHeight);
    const int cellWidth = widestLetter(letters) + gap();
    const int cellHeight = letters[0].height() + gap();
    const int count = static_cast<int>(letters.size());
    const int rows = (count + columns() - 1) / columns();
    const int width = 2 * outerMargin() + columns() * cellWidth - gap();
    const int height = 2 * outerMargin() + rows * cellHeight - gap();
    window_.reset(new Sdl(font.name(), width, height, x, y));
    window_->clear(Color::white());
    drawLetters(letters);
}

std::vector<Bitmap> AlphabetView::renderLetters(const Font &font, int letterHeight)
{
    const std::string alphabet = Alphabet::letters();
    std::vector<Bitmap> letters;
    for (size_t i = 0; i < alphabet.size(); ++i)
    {
        letters.push_back(font.render(alphabet[i], letterHeight));
    }
    return letters;
}

int AlphabetView::widestLetter(const std::vector<Bitmap> &letters)
{
    int widest = 0;
    for (size_t i = 0; i < letters.size(); ++i)
    {
        if (letters[i].width() > widest)
        {
            widest = letters[i].width();
        }
    }
    return widest;
}

void AlphabetView::drawLetters(const std::vector<Bitmap> &letters)
{
    const int widest = widestLetter(letters);
    const int cellWidth = widest + gap();
    const int cellHeight = letters[0].height() + gap();
    for (size_t i = 0; i < letters.size(); ++i)
    {
        const int column = static_cast<int>(i) % columns();
        const int row = static_cast<int>(i) / columns();
        const int x = outerMargin() + column * cellWidth + (widest - letters[i].width()) / 2;
        const int y = outerMargin() + row * cellHeight;
        window_->draw(letters[i], x, y);
    }
}

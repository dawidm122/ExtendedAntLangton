#pragma once

#include <iostream>
#include <memory>
#include <array>
#include <vector>
#include <fstream>
#include <cstdint>

#include "Results.h"
#include "Board.h"
#include "FileOppener.h"
#include "Vector.h"

extern "C" {
#include "gif.h"
}

const constexpr int DELAY = 10; // opoznienie w ms

class GifCreator {
public:
	GifCreator() = delete;
	GifCreator(const Result& result, const std::shared_ptr<TableBoard>& board) :
		result_(result),
		length_(static_cast<uint32_t>(board->getLength())),
		width_(static_cast<uint32_t>(board->getWidth())) {}
    ~GifCreator() = default;
    bool operator<<(const std::string& outputFilePath) {
        
        GifWriter writer = {};

        if (not GifBegin(&writer, outputFilePath.c_str(), width_, length_, DELAY)) {
            InfoPrinter::printMessage("Nie udalo się utworzyc pliku GIF", TypeInfo::ERR);
            return false;
        }

        for (const auto& frame_ptr : result_.getFrames()) {
            
            if (!frame_ptr) {
                InfoPrinter::printMessage("Znaleziono blad w przechowaniu danych w klatkach (nullptr)", TypeInfo::ERR);
                GifEnd(&writer); // Zamknij GIF przed zakończeniem
                return false;
            }
            
            std::vector<uint8_t> image;
            image.reserve(width_ * length_ * 4);

            for (auto y = 0; y < length_; ++y) {
                for (auto x = 0; x < width_; ++x) {
                    char v = (*frame_ptr)[y][x];
                    uint8_t r, g, b, a = 255;

                    switch (v) {
                    case 'A': // ClassicAnt – zielony
                        r = 0; g = 255; b = 0;
                        break;
                    case 'B': // RandAnt – czerwony
                        r = 255; g = 0; b = 0;
                        break;
                    case 'C': // TwoStepAnt – niebieski
                        r = 0; g = 0; b = 255;
                        break;
                    case 'D': // NthStepAnt – fioletowy
                        r = 255; g = 0; b = 255;
                        break;
                    case 'E': // JumpAnt zolty
                        r = 250, g = 250, b = 0;
                        break;
                    default:
                        if (v == 'b' || v == 0) {
                            r = g = b = 255;  // biały
                        }
                        else if (v == 'c') {
                            r = g = b = 0;    // czarny
                        }
                        else if (v == 's') { 
                            r = g = b = 128; // szary
                        }
                    }

                    image.push_back(r);  // R
                    image.push_back(g);  // G
                    image.push_back(b);  // B
                    image.push_back(a);  // A
                }
            }

            /* zapis klatki gif*/
            GifWriteFrame(&writer, image.data(), width_, length_, DELAY);
        }

        GifEnd(&writer);
        InfoPrinter::printMessage("Pomyslnie zapisano plik GIF: " + outputFilePath, TypeInfo::INFO);
        return true;
    }
private:
	Result result_;
    uint32_t length_, width_;
};

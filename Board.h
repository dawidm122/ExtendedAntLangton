#pragma once
#include <iostream>
#include <memory>
#include <array>
#include <mutex>
#include <shared_mutex>

#include "FileOppener.h"
#include "RandomNumGeneration.h"
#include "Ants.h"
#include "Vector"

template<typename T>
concept GetsLocation = requires(T a) {
    { a.getX() } -> std::same_as<int>;
    { a.getY() } -> std::same_as<int>;
};

class TableBoard {
public:
    TableBoard(const size_t& len = 10, const size_t& wid = 10) noexcept :
        board_(std::make_shared<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>()),
        length_(len),
        width_(wid)
    {
        this->fillBoard();
    }

    auto& getBoardMutex() const { return boardMutex_; }

    template<GetsLocation T> void printBoard(std::vector<std::shared_ptr<T>>& vAnts) {
        std::lock_guard lock(boardMutex_);
        for (auto i = 0; i < length_; ++i) {
            for (auto j = 0; j < width_; ++j) {
                auto isAntPrinted = false;
                for (const auto& ant : vAnts) {
                    if (ant->getX() == i and ant->getY() == j) {
                        static auto handle = GetStdHandle(STD_OUTPUT_HANDLE);

                        if (dynamic_cast<ClassicAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki klasycznej, kolor zielony
                            SetConsoleTextAttribute(handle, FOREGROUND_GREEN);
                        }
                        else if (dynamic_cast<RandAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki losowej, kolor czerwony
                            SetConsoleTextAttribute(handle, FOREGROUND_RED);
                        }
                        else if (dynamic_cast<TwoStepAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki dwuetapowej, kolor niebieski
                            SetConsoleTextAttribute(handle, FOREGROUND_BLUE);
                        }
                        else if (dynamic_cast<NthStepAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki N-step, kolor fioletowy
                            SetConsoleTextAttribute(handle, FOREGROUND_BLUE | FOREGROUND_RED);
                        }
                        else if (dynamic_cast<JumpAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki N-step, kolor fioletowy
                            SetConsoleTextAttribute(handle, FOREGROUND_GREEN | FOREGROUND_RED);
                        }


                        std::cout << ant->getTypeChar();
                        SetConsoleTextAttribute(handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
                        isAntPrinted = true;
                        break; // zamkniecie petli
                    }

                }
                if (not isAntPrinted) { std::cout << (*board_)[i][j]; }
            }
            std::cout << "\n";
        }
    }

    template<GetsLocation T> void printBoard(Vector<std::shared_ptr<T>>& vAnts) {
        std::lock_guard lock(boardMutex_);
        for (auto i = 0; i < length_; ++i) {
            for (auto j = 0; j < width_; ++j) {
                auto isAntPrinted = false;
                for (const auto& ant : vAnts) {
                    if (ant->getX() == i and ant->getY() == j) {
                        static auto handle = GetStdHandle(STD_OUTPUT_HANDLE);

                        if (dynamic_cast<ClassicAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki klasycznej, kolor zielony
                            SetConsoleTextAttribute(handle, FOREGROUND_GREEN);
                        }
                        else if (dynamic_cast<RandAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki losowej, kolor czerwony
                            SetConsoleTextAttribute(handle, FOREGROUND_RED);
                        }
                        else if (dynamic_cast<TwoStepAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki dwuetapowej, kolor niebieski
                            SetConsoleTextAttribute(handle, FOREGROUND_BLUE);
                        }
                        else if (dynamic_cast<NthStepAnt<TableBoard>*>(ant.get())) {
                            // Dla mrwki N-step, kolor fioletowy
                            SetConsoleTextAttribute(handle, FOREGROUND_BLUE | FOREGROUND_RED);
                        }

                        std::cout << "A";
                        SetConsoleTextAttribute(handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
                        isAntPrinted = true;
                        break; // zamkniecie petli
                    }

                }
                if (not isAntPrinted) { std::cout << (*board_)[i][j]; }
            }
            std::cout << "\n";
        }
    }

    std::shared_ptr<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>& getBoard() { return board_; }
    auto getLength() const { return length_; }
    auto getWidth() const { return width_; }

private:
    std::shared_ptr<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>> board_;
    size_t length_, width_;
    mutable std::shared_mutex boardMutex_;

    void fillBoard(void) {
        for (auto i = 0; i < length_; ++i) { std::fill((*board_)[i].begin(), (*board_)[i].begin() + width_, 'c'); }
    }
};

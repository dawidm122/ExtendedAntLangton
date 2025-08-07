#pragma once
#include <iostream>
#include <concepts>
#include <memory>
#include <array>
#include <mutex>

#include "Board.h" 
#include "FileOppener.h"

/* koncept uzyty do szablonow mrowek */
template<typename T>
concept GetsBoard = requires(T b) {
    { b.getBoard() } -> std::convertible_to<std::shared_ptr<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>>;
    { b.getLength() } -> std::same_as<size_t>;
    { b.getWidth() } -> std::same_as<size_t>;
};

/* enumeracja potrzebna do implementacji prostej maszyny ruchow */
enum class Move {
    RIGHT = 0,
    LEFT = 1,
    UP = 2,
    DOWN = 3,
    NONE
};

template<GetsBoard T>
class Ant {
public:
    Ant() : Ant(0, 0) {}
    Ant(int x, int y) : x_(x), y_(y) {}
    virtual ~Ant() = default;
    virtual void makeMove(std::shared_ptr<T> table) = 0;
    virtual void changeColor(std::shared_ptr<T> table) = 0;
    virtual int getX(void) const { return x_; }
    virtual int getY(void) const { return y_; }
    virtual Move getLastMove(void) = 0;
    virtual char getTypeChar(void) const = 0;
    virtual void checkPosition(std::shared_ptr<T> table) {
        if (x_ < 0) x_ = static_cast<int>(table->getLength() - 1);
        else if (x_ >= table->getLength()) x_ = 0;
        if (y_ < 0) y_ = static_cast<int>(table->getWidth() - 1);
        else if (y_ >= table->getWidth()) y_ = 0;
    }
    Move turnRight(Move m) {
        switch (m) {
        case Move::UP:    return Move::RIGHT;
        case Move::RIGHT: return Move::DOWN;
        case Move::DOWN:  return Move::LEFT;
        case Move::LEFT:  return Move::UP;
        default:          return Move::LEFT; // domyslny warunek uzyty przy pierwszym ruchu
        }
    }
    Move turnLeft(Move m) {
        switch (m) {
        case Move::UP:    return Move::LEFT;
        case Move::LEFT:  return Move::DOWN;
        case Move::DOWN:  return Move::RIGHT;
        case Move::RIGHT: return Move::UP;
        default:          return Move::RIGHT; // domyslny warunek uzyty przy pierwszym ruchu
        }
    }
protected:
    int x_, y_;
    mutable std::mutex antMutex_;
};

template<GetsBoard T>
class ClassicAnt : public Ant<T> {
public:
    ClassicAnt(int x, int y) :
        lastMove_(Move::NONE),
        Ant<T>(x, y) {}
    ClassicAnt() : ClassicAnt(0, 0) {}

    void makeMove(std::shared_ptr<T> table) override {
        std::scoped_lock lock(this->antMutex_, table->getBoardMutex());

        this->changeColor(table); // zmień kolor i ustaw kierunek na podstawie pola

        // Teraz wykonaj ruch
        switch (lastMove_) {
        case Move::UP:    --this->x_; break;
        case Move::DOWN:  ++this->x_; break;
        case Move::LEFT:  --this->y_; break;
        case Move::RIGHT: ++this->y_; break;
        default: { ++this->x_; break; }
        }

        this->checkPosition(table); // popraw pozycję jeśli poza planszą

        // teraz pobierz planszę i oceń nowe pole (bezpiecznie po sprawdzeniu pozycji)
        auto& board = table->getBoard();
        char field = (*board)[getX()][getY()];

        if (field == 'c') {
            lastMove_ = this->turnRight(lastMove_);
        }
        else if (field == 'b') {
            lastMove_ = this->turnLeft(lastMove_);
        }
        else if (field == 's') {
            lastMove_ = (RandGen::getRandValInRange(0, 100) < 50) ? this->turnRight(lastMove_) : this->turnLeft(lastMove_);
        }
    }


    int getX(void) const override { return this->x_; }
    int getY(void) const override { return this->y_; }
    Move getLastMove(void) override { return lastMove_; }
    char getTypeChar(void) const override { return 'A'; }
private:
    Move lastMove_;
    void changeColor(std::shared_ptr<T> table) override {
        auto& board = table->getBoard(); // pobranie planszy

        switch ((*board)[this->x_][this->y_]) {
        case 'c': {
            (*board)[this->x_][this->y_] = 'b';
            this->turnRight(lastMove_);
            break;
        }
        case 'b': {
            (*board)[this->x_][this->y_] = 's';
            this->turnLeft(lastMove_);
            break;
        }
        case 's': {
            (*board)[this->x_][this->y_] = 'c';
            this->turnLeft(lastMove_);
            break;
        }
        default: {
            (*board)[this->x_][this->y_] = 'c';
            this->turnLeft(lastMove_);
            break;
        }
        }

    }
    void inline checkPosition(const std::shared_ptr<T> table) override {
        if (this->x_ < 0) this->x_ = static_cast<int>(table->getLength() - 1);
        else if (this->x_ >= table->getLength()) this->x_ = 0;
        if (this->y_ < 0) this->y_ = static_cast<int>(table->getWidth() - 1);
        else if (this->y_ >= table->getWidth()) this->y_ = 0;
    }
};

/* mrowka wykonujaca ruch w losowa strone*/
template<GetsBoard T>
class RandAnt : public Ant<T> {
public:
    RandAnt(int x, int y) : Ant<T>(x, y), dist_(Distribution::Uniform) {}
    RandAnt(int x, int y, Distribution dist) : Ant<T>(x, y), dist_(dist) {}
    RandAnt() : RandAnt(0, 0) {}
    ~RandAnt() = default;
    void makeMove(std::shared_ptr<T> table) override {
        std::scoped_lock lock(this->antMutex_, table->getBoardMutex());
        this->changeColor(table);
        auto randVal = RandGen::getRandValInRange(0, 100, dist_);
        if (randVal < 25) { --this->x_; }
        else if (randVal < 50) { ++this->x_; }
        else if (randVal < 75) { --this->y_; }
        else { ++this->y_; }
        this->checkPosition(table);
    }
    int getX() const override { return this->x_; }
    int getY() const override { return this->y_; }
    char getTypeChar(void) const override { return 'B'; }

    [[deprecated("Nie uzywac dla mrowki RandAnt, ostatni ruch nie ma znaczenia")]]
    Move getLastMove() override { return Move::NONE; }
private:

    Distribution dist_;

    void changeColor(std::shared_ptr<T> table) override {
        auto& board = table->getBoard(); // pobranie planszy
        auto val = RandGen::getRandValInRange(0, 300, dist_);

        /* kolor pola jest losowo zmieniany */
        if (val < 100) {
            (*board)[getX()][getY()] = 'c';
        }
        else if (val < 200) {
            (*board)[getX()][getY()] = 'b';
        }
        else if (val < 300) {
            (*board)[getX()][getY()] = 's';
        }
    }

    void inline checkPosition(std::shared_ptr<T> table) override {
        if (this->x_ < 0) this->x_ = static_cast<int>(table->getLength() - 1);
        else if (this->x_ >= table->getLength()) this->x_ = 0;
        if (this->y_ < 0) this->y_ = static_cast<int>(table->getWidth() - 1);
        else if (this->y_ >= table->getWidth()) this->y_ = 0;
    }
};

/* mrowka wykonujaca ruch na podstawie dwoch poprzednich krokow */
template<GetsBoard T>
class TwoStepAnt : public Ant<T> {
public:
    TwoStepAnt(int x = 0, int y = 0) :
        lastMove_(Move::NONE),
        secondLastMove_(Move::NONE),
        Ant<T>(x, y) {}
    ~TwoStepAnt() = default;
    void makeMove(std::shared_ptr<T> table) override {
        std::scoped_lock lock(this->antMutex_, table->getBoardMutex());
        this->changeColor(table);
        this->chooseDirection(table);
        this->checkPosition(table);
    }

    Move getLastMove() override { return lastMove_; }
    Move getSecondLastMove(void) { return secondLastMove_; }
    int getX() const override { return this->x_; }
    int getY() const override { return this->y_; }
    char getTypeChar(void) const override { return 'C'; }
private:
    Move lastMove_;
    Move secondLastMove_;

    void inline changeColor(std::shared_ptr<T> table) {
        auto& board = table->getBoard(); // pobranie planszy

        switch ((*board)[this->x_][this->y_]) {
        case 'c': {
            (*board)[this->x_][this->y_] = 'b';
            this->turnRight(lastMove_);
            break;
        }
        case 'b': {
            (*board)[this->x_][this->y_] = 's';
            this->turnLeft(lastMove_);
            break;
        }
        case 's': {
            (*board)[this->x_][this->y_] = 'c';

            (RandGen::getRandValInRange(0, 100) < 50) ? this->turnLeft(lastMove_) : this->turnRight(lastMove_);

            break;
        }
        default: {
            (*board)[this->x_][this->y_] = 'c';
            this->turnLeft(lastMove_);
            break;
        }
        }
    }

    void inline chooseDirection(std::shared_ptr<T> table) {
        auto lastMoveBackup = lastMove_; // zachowanie kopii poprzedniego ruchu
        auto& board = table->getBoard(); // pobranie planszy

        /* sprawdzenie czy obecne pole jest koloru bialego */
        bool wasWhite = ((*board)[this->x_][this->y_] == 'b');
        switch (secondLastMove_) {
        case Move::NONE: {
            if (lastMove_ == Move::NONE) {
                if (wasWhite) {
                    lastMove_ = static_cast<Move>(RandGen::getRandValInRange(0, 3));
                }
                else {
                    lastMove_ = Move::LEFT;
                }
            }
            else {
                if (not wasWhite) {
                    switch (secondLastMove_) {
                    case Move::DOWN: lastMove_ = Move::RIGHT; break;
                    case Move::UP: lastMove_ = Move::LEFT; break;
                    case Move::RIGHT: lastMove_ = Move::DOWN; break;
                    case Move::LEFT: lastMove_ = Move::UP; break;
                    default: lastMove_ = Move::LEFT; break;
                    }
                }
                else {
                    if ((*board)[this->x_][this->y_] == 'c') { lastMove_ = Move::LEFT; }
                    else { lastMove_ = Move::DOWN; }
                }
            }
            break;
        }
        default: {
            if (not wasWhite) {
                switch (secondLastMove_) {
                case Move::DOWN: lastMove_ = Move::RIGHT; break;
                case Move::UP: lastMove_ = Move::LEFT; break;
                case Move::RIGHT: lastMove_ = Move::DOWN; break;
                case Move::LEFT: lastMove_ = Move::UP; break;
                default: lastMove_ = Move::LEFT; break;
                }
            }
            else {
                switch (secondLastMove_) {
                case Move::DOWN: lastMove_ = Move::LEFT; break;
                case Move::UP: lastMove_ = Move::RIGHT; break;
                case Move::RIGHT: lastMove_ = Move::UP; break;
                case Move::LEFT: lastMove_ = Move::DOWN; break;
                default: lastMove_ = Move::UP; break;
                }
            }
            break;
        }
        }

        switch (lastMove_) {
        case Move::UP:    --this->x_; break;
        case Move::DOWN:  ++this->x_; break;
        case Move::LEFT:  --this->y_; break;
        case Move::RIGHT: ++this->y_; break;
        default: ++this->y_;  break;
        }
        secondLastMove_ = lastMoveBackup; // zachowanie poprzedniego ruchu
    }

    void inline checkPosition(std::shared_ptr<T> table) override {
        if (this->x_ < 0) this->x_ = static_cast<int>(table->getLength() - 1);
        else if (this->x_ >= table->getLength()) this->x_ = 0;
        if (this->y_ < 0) this->y_ = static_cast<int>(table->getWidth() - 1);
        else if (this->y_ >= table->getWidth()) this->y_ = 0;
    }

};

/* stale wykorzystane do porawnej implementacji klasy NthStepAnt */
constexpr int MIN_NUMBER_STEPS = 2;
constexpr int MAX_NUMBER_STEPS = 15;
constexpr int DEFAULT_NUMBER_STEPS = 10;

/* mrowka wykonujaca N krokow w dowolnym kierunku */
template<GetsBoard T>
class NthStepAnt : public Ant<T> {
public:
    NthStepAnt(int x = 0, int y = 0, int N = DEFAULT_NUMBER_STEPS) :
        N_(checkNumberOfSteps(N)),
        currentStepNumber_(0),
        lastMove_(Move::NONE),
        Ant<T>(x, y) {}
    ~NthStepAnt() = default;
    void makeMove(std::shared_ptr<T> table) override {
        std::scoped_lock lock(this->antMutex_, table->getBoardMutex());

        if (lastMove_ == Move::NONE) {
            lastMove_ = static_cast<Move>(RandGen::getRandValInRange(0, 3));
            currentStepNumber_ = 0;
        }
        else if (currentStepNumber_ < N_) {
            ++currentStepNumber_;
        }
        else {
            auto& board = table->getBoard();

            if ((*board)[getX()][getY()] == 'c') {
                lastMove_ = this->turnLeft(lastMove_);
            }
            else if ((*board)[getX()][getY()] == 'b') {
                lastMove_ = this->turnRight(lastMove_);
            }
            else if ((*board)[getX()][getY()] == 'c') {
                lastMove_ = this->turnRight(lastMove_);
            }

            currentStepNumber_ = 0;
        }

        this->changeColor(table);

        switch (lastMove_) {
        case Move::UP:    --this->x_; break;
        case Move::DOWN:  ++this->x_; break;
        case Move::LEFT:  --this->y_; break;
        case Move::RIGHT: ++this->y_; break;
        default:          ++this->y_; break;
        }

        checkPosition(table);
    }

    int getX() const override { return this->x_; }
    int getY() const override { return this->y_; }
    Move getLastMove() override { return lastMove_; }
    size_t getNumOfSteps() const { return N_; }
    char getTypeChar(void) const override { return 'D'; }

private:
    const size_t N_;
    size_t currentStepNumber_;
    Move   lastMove_;

    void inline changeColor(std::shared_ptr<T> table) {
        auto& board = table->getBoard();

        switch ((*board)[getX()][getY()]) {
        case 'c': {
            (*board)[this->x_][this->y_] = 'b';
            break;
        }
        case 'b': {
            (*board)[this->x_][this->y_] = 's';
            break;
        }
        case 's': {
            (*board)[this->x_][this->y_] = 'c';
            break;
        }
        }
    }

    void inline checkPosition(std::shared_ptr<T> table) override {
        if (this->x_ < 0) this->x_ = static_cast<int>(table->getLength() - 1);
        else if (this->x_ >= table->getLength()) this->x_ = 0;
        if (this->y_ < 0) this->y_ = static_cast<int>(table->getWidth() - 1);
        else if (this->y_ >= table->getWidth()) this->y_ = 0;
    }

    size_t checkNumberOfSteps(const int& N) {
        if (N < static_cast<int>(MIN_NUMBER_STEPS)) {
            InfoPrinter::printMessage("Liczba kroków dla mrówki jest za mała!", TypeInfo::ERR);
            return static_cast<size_t>(MIN_NUMBER_STEPS);
        }
        else if (N > static_cast<int>(MAX_NUMBER_STEPS)) {
            InfoPrinter::printMessage("Liczba kroków dla mrówki jest za duża!", TypeInfo::ERR);
            return static_cast<size_t>(MAX_NUMBER_STEPS);
        }
        else {
            return static_cast<size_t>(N);
        }
    }
};

constexpr int DEFAULT_STEP_SIZE = 3;

/* mrowka skaczaca co jeden, dwa lub trzy pola */
template<GetsBoard T>
class JumpAnt : public Ant<T> {
public:
    JumpAnt() = delete;
    JumpAnt(int x = 0, int y = 0, int stepSize = DEFAULT_STEP_SIZE) : Ant<T>(x, y), lastMove_(Move::NONE), stepSize_(stepSize) {}
    ~JumpAnt() = default;
    void makeMove(std::shared_ptr<T> table) override {
        std::scoped_lock lock(this->antMutex_, table->getBoardMutex());
        auto board = table->getBoard();
        auto color = (*board)[getX()][getY()];
        this->changeColor(table);
        switch (lastMove_) {
        case Move::NONE:
            lastMove_ = static_cast<Move>(RandGen::getRandValInRange(0, 3));
            break;
        case Move::LEFT:
            if (color == 'c') lastMove_ = Move::RIGHT;
            else if (color == 's') lastMove_ = Move::DOWN;
            else if (color == 'b') lastMove_ = Move::UP;
            break;
        case Move::RIGHT:
            if (color == 'c') lastMove_ = Move::DOWN;
            else if (color == 's') lastMove_ = Move::LEFT;
            else if (color == 'b') lastMove_ = Move::UP;
            break;
        case Move::DOWN:
            if (color == 'c') lastMove_ = Move::UP;
            else if (color == 's') lastMove_ = Move::RIGHT;
            else if (color == 'b') lastMove_ = Move::LEFT;
            break;
        case Move::UP:
            if (color == 'c') lastMove_ = Move::LEFT;
            else if (color == 's') lastMove_ = Move::DOWN;
            else if (color == 'b') lastMove_ = Move::RIGHT;
            break;
        default:
            lastMove_ = static_cast<Move>(RandGen::getRandValInRange(0, 3));
            break;
        }

        switch (lastMove_) {
        case Move::UP:    this->x_ -= stepSize_; break;
        case Move::DOWN:  this->x_ += stepSize_; break;
        case Move::LEFT:  this->y_ -= stepSize_; break;
        case Move::RIGHT: this->y_ += stepSize_; break;
        default:          this->y_ += stepSize_; break;
        }

        this->checkPosition(table);
    }

    int getX() const override { return this->x_; }
    int getY() const override { return this->y_; }
    Move getLastMove(void) { return lastMove_; }
    char getTypeChar(void) const override { return 'E'; }
private:
    Move lastMove_;
    int stepSize_;
    void inline changeColor(std::shared_ptr<T> table) {
        auto& board = table->getBoard();
        const auto& color = (*board)[getX()][getY()];
        switch (color) {
        case 'c': {
            (*board)[this->x_][this->y_] = 'b';
            break;
        }
        case 'b': {
            (*board)[this->x_][this->y_] = 's';
            break;
        }
        case 's': {
            (*board)[this->x_][this->y_] = 'c';
            break;
        }
        }
    }

    void checkPosition(std::shared_ptr<T> table) override {
        if (this->x_ < 0) this->x_ = static_cast<int>(table->getLength() - 1);
        else if (this->x_ >= table->getLength()) this->x_ = 0;
        if (this->y_ < 0) this->y_ = static_cast<int>(table->getWidth() - 1);
        else if (this->y_ >= table->getWidth()) this->y_ = 0;
    }
};

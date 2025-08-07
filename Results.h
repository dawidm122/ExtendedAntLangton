#pragma once

#include <iostream>
#include <array>
#include <memory>
#include <vector>
#include <mutex>

#include "Ants.h"
#include "FileOppener.h"
extern "C" {
#include "gif.h" // import zewnetrznej biblioteki w jezyku C
}

struct Result {
public:
	Result(std::string path = DEFAULT_OUTPUT_FILE_PATH) :
		path_(path),
		frames_(std::vector<std::shared_ptr<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>>{}) {}
    Result(const Result&) = default;
    Result(Result&&) noexcept = default;
    Result& operator=(const Result&) = default;
    Result& operator=(Result&&) noexcept = default;
	auto getPath(void) const { return path_; }
    void addFrame(std::shared_ptr<TableBoard>& table, const std::vector<std::shared_ptr<Ant<TableBoard>>>& vAnts) {
        
        /* zajecie mutexu do tablicy */
        std::lock_guard<std::shared_mutex> lock(table->getBoardMutex());

        /* kopia ramki */
        auto frame = std::make_shared<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>(*(table->getBoard()));

        /* wstawienie znaku mrowki w wspolrzednych mrowek */
        for (const auto& ant_ptr : vAnts) { 
            (*frame)[ant_ptr->getX()][ant_ptr->getY()] = ant_ptr->getTypeChar();
        }

        frames_.push_back(frame); // dodanie nowej ramki 'filmu'
    }

	auto& getFrames(void) { return frames_; }
private:
	std::string path_;
	std::vector<std::shared_ptr<std::array<std::array<char, MAX_WIDTH>, MAX_LENGTH>>> frames_;
};
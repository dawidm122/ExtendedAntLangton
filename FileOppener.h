#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#define NOMINMAX
#include <windows.h>
#include <algorithm>

#include "RandomNumGeneration.h"
#include "Vector.h"

constexpr auto DEFAULT_OUTPUT_FILE_PATH = "output.gif";

/* minimalne wartosci ramki */
constexpr int MIN_WIDTH = 5;
constexpr int MIN_LENGTH = 5;
constexpr int MIN_ANT_NUM = 1;
constexpr int MIN_TOURS_NUM = 20;

/* maksymalne wartosci ramki */
constexpr int MAX_WIDTH = 1000;
constexpr int MAX_LENGTH = 1000;
constexpr int MAX_ANT_NUM = 100;
constexpr int MAX_TOURS_NUM = 10000;

enum class TypeInfo {
	ERR,
	INFO,
	WARN
};

class InfoPrinter {
public:
	static void printMessage(const std::string& message = "Nie otwarto pliku", const TypeInfo& typeInfo = TypeInfo::ERR) {
		auto handle = GetStdHandle(STD_OUTPUT_HANDLE);
		auto color = 0;
		auto sign = "";
		switch (typeInfo) {
		case TypeInfo::ERR: {
			color = FOREGROUND_RED;
			sign = "ERROR";
			break;
		}
		case TypeInfo::INFO: {
			color = FOREGROUND_GREEN;
			sign = "INFO";
			break;
		}
		case TypeInfo::WARN: {
			color = FOREGROUND_RED | FOREGROUND_GREEN;
			sign = "WARNING";
			break;
		}
		}

		std::cout << "[";
		SetConsoleTextAttribute(handle, color);
		std::cout << sign;
		SetConsoleTextAttribute(handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE); // ponowne ustawienie bialego koloru napisow
		std::cout << "] ";

		std::cout << message;

		std::cout << " [";
		SetConsoleTextAttribute(handle, color);
		std::cout << sign;
		SetConsoleTextAttribute(handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE); // ponowne ustawienie bialego koloru napisow
		std::cout << "]\n";
	}
};

/* klasa otwierajaca plik wejsciowy */
struct FileOppener {
public:
	FileOppener(const std::string& path) : path_(path) {}
	FileOppener() : FileOppener("./InputArgs.txt") {}
	~FileOppener() = default;
	auto& getPath() const { return path_; }
	bool openFile() {
		std::ifstream file(path_); // proba otwarcia pliku

		if (not file.is_open()) {
			InfoPrinter::printMessage("Nie udalo sie otworzyc pliku! ", TypeInfo::ERR);
			return false;
		}
		else {
			InfoPrinter::printMessage("Pomyslnie otwarto plik", TypeInfo::INFO);
			std::string row;
			while (std::getline(file, row)) { content_.push_back(row); }
			return true;
		}
	}

	auto& getContent() const { return content_; }
private:
	std::string path_;
	std::vector<std::string> content_;

};

class ArgInterpreter {
public:
	/* konstrutor wywolany gdy powiedzie sie otwarcie pliku */
	explicit ArgInterpreter(std::vector<std::string> args) :
		args_(std::move(args)),
		ant_num_(0),
		width_(0),
		length_(0),
		tours_(0),
		outputFilePath_("") {}
	ArgInterpreter() :
		args_(std::vector<std::string>{}),
		ant_num_(MIN_ANT_NUM),
		width_(MIN_WIDTH),
		length_(MIN_LENGTH),
		tours_(MIN_TOURS_NUM),
		outputFilePath_(DEFAULT_OUTPUT_FILE_PATH) {
		interpeteArgs();
	}
	~ArgInterpreter() = default;
	auto& getArgs(void) { return args_; }
	void interpeteArgs(void) {
		for (const std::string& line : args_) {
			if (line[0] == '#' or line.empty()) continue;  
				auto pos = line.find('=');
				std::string key = line.substr(0, pos);
				std::string valStr = (pos != std::string::npos and pos + 1 < line.size()) ? line.substr(pos + 1) : "";
				int value = 0;

				if (!valStr.empty()) {
					try {
						value = std::stoi(valStr);
					}
					catch (const std::invalid_argument&) {
						value = 5;
					}
				}

				if (key == "-szerokosc") {
					if (value < 0) InfoPrinter::printMessage("Szerokosc planszy nie moze byc ujemna", TypeInfo::ERR);
					else if (value < MIN_WIDTH) InfoPrinter::printMessage("Szerokosc planszy jest za mala", TypeInfo::WARN);
					else if (value > MAX_WIDTH) InfoPrinter::printMessage("Szerokosc planszy jest za duza", TypeInfo::WARN);
					width_ = std::clamp(value, MIN_WIDTH, MAX_WIDTH);
				}
				else if (key == "-dlugosc") {
					if (value < 0) InfoPrinter::printMessage("Dlugosc planszy nie moze byc ujemna", TypeInfo::ERR);
					else if (value < MIN_LENGTH) InfoPrinter::printMessage("Dlugosc planszy jest za mala", TypeInfo::WARN);
					else if (value > MAX_LENGTH) InfoPrinter::printMessage("Dlugosc planszy jest za duza", TypeInfo::WARN);
					length_ = std::clamp(value, MIN_LENGTH, MAX_LENGTH);
				}
				else if (key == "-liczba_mrowek") {
					if (value < 0) InfoPrinter::printMessage("Liczba mrowek nie moze byc ujemna", TypeInfo::ERR);
					else if (value < MIN_ANT_NUM) InfoPrinter::printMessage("Liczba mrowek jest za mala", TypeInfo::WARN);
					else if (value > MAX_ANT_NUM) InfoPrinter::printMessage("Maksymalna liczba mrowek zostala przekroczona!", TypeInfo::WARN);
					ant_num_ = std::clamp(value, MIN_ANT_NUM, MAX_ANT_NUM);
				}
				else if (key == "-ilosc_tur") {
					if (value < 0) InfoPrinter::printMessage("Liczba tur nie moze byc ujemna!", TypeInfo::ERR);
					else if (value < MIN_TOURS_NUM) InfoPrinter::printMessage("Liczba tur jest zbyt mala!", TypeInfo::WARN);
					else if (value > MAX_TOURS_NUM) InfoPrinter::printMessage("Liczba tur jest zbyt wysoka", TypeInfo::WARN);
					tours_ = std::clamp(value, MIN_TOURS_NUM, MAX_TOURS_NUM);
				}
				else if (key == "-plik_wynikowy") {
					if (!valStr.empty()) {
						outputFilePath_ = valStr;
					}
					else {
						InfoPrinter::printMessage("Brak cieki do pliku wynikowego. Ustawiono domyln.", TypeInfo::WARN);
						outputFilePath_ = DEFAULT_OUTPUT_FILE_PATH;
					}
				}
				else if (key == "-ilosc_krokow_w_jednym_kierunku") {

					if (value < 0) InfoPrinter::printMessage("Liczba krokow nie moze byc ujemna!", TypeInfo::ERR);
					else if (value < 2) InfoPrinter::printMessage("Liczba krokow jest zbyt mala! (NthStepAnt)", TypeInfo::WARN);
					else if (value > 15) InfoPrinter::printMessage("Liczba krokow jest zbyt wysoka! (NthStepAnt)", TypeInfo::WARN);

					StepNum_ = std::clamp(value, 2, 15);
				}
				else if (key == "-rozklad_liczb_losowych") {
					
					switch (value) {
					case 0: dist_ = Distribution::Uniform; break;
					case 1: dist_ = Distribution::Binomial; break;
					case 2: dist_ = Distribution::Geometric; break;
					case 3: dist_ = Distribution::Poisson; break;
					default: {
						InfoPrinter::printMessage("Argument dot. rozkladu liczb losowych jest nie poprawny, ustawiono Uniform", TypeInfo::WARN);
						dist_ = Distribution::Uniform;
						break;
					}	
					}
				}
				else if (key == "-liczba_mrowek_klasycznych") {
					if (value > 0) classicAntNum_ = static_cast<size_t>(value);
				}
				else if (key == "-liczba_mrowek_losowych") {
					if (value > 0) randAntNum_ = static_cast<size_t>(value);
				}
				else if (key == "-liczba_mrowek_pamietajacych") {
					if (value > 0) twoStepAntNum_ = static_cast<size_t>(value);
				}
				else if (key == "-liczba_mrowek_liniowych") {
					if (value > 0) nthStepAntNum_ = static_cast<size_t>(value);
				}
				else if (key == "-liczba_mrowek_skaczacych") {
					if (value > 0) jumpAntNum_ = static_cast<size_t>(value);
				}
				else {
					InfoPrinter::printMessage("Nieznany argument: " + key, TypeInfo::WARN);
				}
		}
	}

	/* gettery */
	auto& getWidth(void) const { return width_; }
	auto& getLength(void) const { return length_; }
	auto& getAntNum(void) const { return ant_num_; }
	auto& getTours(void) const { return tours_; }
	auto& getOutputFilePath(void) const { return outputFilePath_; }
	auto& getClassicAntNum(void) const { return classicAntNum_; }
	auto& getRandAntNum(void) const { return randAntNum_; }
	auto& getTwoStepAntNum(void) const { return twoStepAntNum_; }
	auto& getNthStepAntNum(void) const { return nthStepAntNum_; }
	auto& getJumpAntNum(void) const { return jumpAntNum_; }
	auto& getNumOfSteps(void) const { return StepNum_; }
	auto& getDistribution(void) const { return dist_; }
private:
	std::vector<std::string> args_;
	int ant_num_, width_, length_, tours_;

	/* ilosc mrowek konkretnego rodzaju */
	size_t classicAntNum_ = 0;
	size_t randAntNum_ = 0;
	size_t twoStepAntNum_ = 0;
	size_t nthStepAntNum_ = 0;
	size_t jumpAntNum_ = 0;

	/* parametry dla NthStepAnt*/
	size_t StepNum_ = 0;

	Distribution dist_ = Distribution::Uniform;

	std::string outputFilePath_;
};

#pragma once
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>

#include "FileOppener.h"
#include "Board.h"
#include "RandomNumGeneration.h"
#include "Ants.h"
#include "Results.h"
#include "AntsCreator.h"
#include "ThreadAnts.h"
#include "GifCreator.h"
#include "Vector.h"


class Program {
public:
	Program() = delete;
	Program(const std::string& path) : path_(path) {}
	inline void startProgram(void) const {
        FileOppener fo(path_);
        std::vector<std::shared_ptr<Ant<TableBoard>>> vAnts;
        std::vector<std::jthread> vThreads;


        if (fo.openFile()) {
            auto ptr_ai = std::make_shared<ArgInterpreter>(fo.getContent());
            ptr_ai->interpeteArgs();
            auto result = Result(ptr_ai->getOutputFilePath());

            AntCreator::createAnts(ptr_ai, vAnts);
            auto table = std::make_shared<TableBoard>(
                ptr_ai->getWidth(),
                ptr_ai->getLength()
                );

            /* wlasciwy program */
            Simulation::createAntThread(vAnts, table, vThreads, result, ptr_ai->getTours());
            auto gifCreator = GifCreator(result, table);

            if (not (gifCreator << ptr_ai->getOutputFilePath())) {
                InfoPrinter::printMessage("Nie udalo sie utworzyc pliku wynikowego", TypeInfo::ERR);
            }

        }
        else {
            InfoPrinter::printMessage("Nie otwarto pliku wejsciowego", TypeInfo::INFO);
            auto ptr_ai = std::make_shared<ArgInterpreter>(); // konstruktor domyslny ArgInterpreter
            auto result = Result();
            AntCreator::createAnts(ptr_ai, vAnts);
            auto table = std::make_shared<TableBoard>();

            /* wlasciwy program */
            Simulation::createAntThread(vAnts, table, vThreads, result, ptr_ai->getTours());
            GifCreator gifCreator(result, table);
            if (not (gifCreator << ptr_ai->getOutputFilePath())) {
                InfoPrinter::printMessage("Nie utworzono pliku wynikowego", TypeInfo::INFO);
            }
        }
	}
private:
	std::string path_;
};
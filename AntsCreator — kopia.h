#pragma once

#include <iostream>
#include <memory>
#include <vector>

#include "Ants.h"
#include "FileOppener.h"
#include "Board.h"
#include "RandomNumGeneration.h"
#include "Vector.h"

struct AntCreator {
    static void createAnts(std::shared_ptr<ArgInterpreter>& ptr_ai,
        std::vector<std::shared_ptr<Ant<TableBoard>>>& vAnts) {
        vAnts.clear();
        const int totalAntNum = static_cast<int>(ptr_ai->getAntNum());
        int classicAntNum = static_cast<int>(ptr_ai->getClassicAntNum());
        int randAntNum = static_cast<int>(ptr_ai->getRandAntNum());
        int twoStepAntNum = static_cast<int>(ptr_ai->getTwoStepAntNum());
        int nthStepAntNum = static_cast<int>(ptr_ai->getNthStepAntNum());
        int jumpAntNum = static_cast<int>(ptr_ai->getJumpAntNum());

        vAnts.reserve(totalAntNum);

        // Tworzymy po kolei mrwki, a do wyczerpania totalAntNum
        for (auto i = 0; i < totalAntNum; ++i) {
            if (classicAntNum-- > 0) {
                vAnts.push_back(std::make_shared<ClassicAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1)
                    ));
            }
            else if (randAntNum-- > 0) {
                vAnts.push_back(std::make_shared<RandAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1),
                    ptr_ai->getDistribution()
                    ));
            }
            else if (twoStepAntNum-- > 0) {
                vAnts.push_back(std::make_shared<TwoStepAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1)
                    ));
            }
            else if (nthStepAntNum-- > 0) {
                vAnts.push_back(std::make_shared<NthStepAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1),
                    ptr_ai->getNumOfSteps() // losowanie od 1 do 5 dlugosci kroku mrowki
                    ));
            }
            else if (jumpAntNum-- > 0) {
                vAnts.push_back(std::make_shared<JumpAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1)
                    ));
            }
            else {
                vAnts.push_back(std::make_shared<ClassicAnt<TableBoard>>(
                    RandGen::getRandValInRange(0, ptr_ai->getLength() - 1),
                    RandGen::getRandValInRange(0, ptr_ai->getWidth() - 1))
                );
            }
        }

        size_t sumRequested = ptr_ai->getClassicAntNum()
            + ptr_ai->getRandAntNum()
            + ptr_ai->getTwoStepAntNum()
            + ptr_ai->getNthStepAntNum()
            + ptr_ai->getJumpAntNum();

        if (sumRequested < totalAntNum) {
            InfoPrinter::printMessage("Liczba okreslonych mrowek jest zbyt mala, usupelniono je zwyczajnymi mrowkami (classic Ant)", TypeInfo::WARN);
        }
        else if (sumRequested > totalAntNum) {
            InfoPrinter::printMessage("Za duzo okreslonych mrowek, nadmiar zignorowany", TypeInfo::WARN);
        }
    }
};

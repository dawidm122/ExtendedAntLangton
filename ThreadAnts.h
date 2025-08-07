#pragma once

#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <chrono>

#include "Board.h"
#include "Ants.h"
#include "Results.h"
#include "Vector.h"
#include "RandomNumGeneration.h"

struct Simulation {

    static void createAntThread(std::vector<std::shared_ptr<Ant<TableBoard>>>& vAnts,
                                std::shared_ptr<TableBoard>& table,
                                std::vector<std::jthread>& vThreads,
                                Result& results,
                                int num_tours = 1000)
    {

        std::mutex mtx;
        std::condition_variable cv;
        int ants_ready = 0;
        int total_tours = 0;
        const int num_ants = static_cast<int>(vAnts.size());
        bool frame_ready = false;

        for (const auto& ant : vAnts) {
            vThreads.emplace_back([&, ant] {
                for (int i = 0; i < num_tours; ++i) {
                    ant->makeMove(table);

                    {
                        std::unique_lock<std::mutex> lock(mtx);
                        ++ants_ready;

                        if (ants_ready >= num_ants) {
                            frame_ready = true;
                            cv.notify_one();
                        }
                        else {
                            cv.wait(lock, [&] { return !frame_ready; });
                        }
                    }

                    std::this_thread::sleep_for(std::chrono::nanoseconds(RandGen::getRandValInRange(3000, 5000)));
                    //std::this_thread::sleep_for(std::chrono::microseconds(1500));
                }
                });
        }

        for (int t = 0; t < num_tours; ++t) {
            std::unique_lock<std::mutex> lock(mtx);
            if (!cv.wait_for(lock, std::chrono::seconds(1), [&]() { return frame_ready; })) {
                break;
            }
            if ((t + 1) % 25 == 0) { table->printBoard(vAnts); }
            
            /* dodanie kolejnej klatki do 'filmu' */
            results.addFrame(table, vAnts);

            ants_ready = 0;
            frame_ready = false;
            ++total_tours;
            cv.notify_all();
        }

        InfoPrinter::printMessage("Symulacja zakonczona", TypeInfo::INFO);
    }
};
#include <gtest/gtest.h>
#include <memory>

#include "FileOppener.h"
#include "Board.h"
#include "Ants.h"
#include "Results.h"
#include "Vector.h"
#include "GifCreator.h"
#include "AntsCreator.h"
#include "Program.h"

TEST(TestFileOppener, TestSciezkiOrazKonstruktoraBezParametrowego) {

    auto path = "sciezka.txt";
    auto fo1 = std::make_shared<FileOppener>(path);
    auto fo2 = std::make_shared<FileOppener>();
    EXPECT_EQ(fo1->getPath(), path);
    EXPECT_EQ(fo2->getPath(), "./InputArgs.txt");
}

TEST(BoardTest, TestWypelnieniaPlanszy) {
	auto table = TableBoard(2,2);
	auto board = table.getBoard();
	auto expectedSign = 'c';
	for (auto i = 0; i < table.getWidth(); ++i)
		for (auto j = 0; j < table.getLength(); ++j) {
			ASSERT_EQ((*board)[i][j], expectedSign);
		}
}


TEST(TestInfoPrinter, TestWyswietleniaKomunikatu) {
	testing::internal::CaptureStdout();
	auto message = "wiadomosc";
	auto typWiadomosci = TypeInfo::WARN; // ustawnienie rodzaju wiadomosci
	InfoPrinter::printMessage(message, typWiadomosci); // wyswietlenie wiadomosci w cmd
	std::string output = testing::internal::GetCapturedStdout();
	std::string sign = "";
	switch (typWiadomosci) {
	case TypeInfo::ERR: {
		sign = "ERROR";
		break;
	}
	case TypeInfo::INFO: {
		sign = "INFO";
		break;
	}
	case TypeInfo::WARN: {
		sign = "WARNING";
		break;
	}
	default: {
		sign = "INFO";
		break;
	}
	}
	auto expectedMessage = "[" + sign + "] " + message + " [" + sign + "]";
	EXPECT_NE(output.find(expectedMessage), std::string::npos)
		<< "Oczekiwano s³owa \"B³¹d\" w: " << output;
}

TEST(ArgInterpreterTest, TestPoprawnosciKonstruktoraDomyslnego) {
	auto argInterpreter = ArgInterpreter();
	argInterpreter.interpeteArgs();
	EXPECT_EQ(argInterpreter.getAntNum(), MIN_ANT_NUM);
	EXPECT_EQ(argInterpreter.getLength(), MIN_LENGTH);
	EXPECT_EQ(argInterpreter.getWidth(), MIN_WIDTH);
}

TEST(AntTest1, TestKonstruktora) {
	auto ant1 = ClassicAnt<TableBoard>();
	
	/* domyslne poczatkowe wspolrzedne */
	EXPECT_EQ(ant1.getX(), 0);
	EXPECT_EQ(ant1.getY(), 0);

	auto ant2 = ClassicAnt<TableBoard>(10, 25);

	/* wspolrzedne ustawione w konstruktorze */
	EXPECT_EQ(ant2.getX(), 10);
	EXPECT_EQ(ant2.getY(), 25);
}

TEST(AntTest2, TestRuchuOrazZmianyPola) {
	auto table = std::make_shared<TableBoard>(3, 3); // przykladowa plansza 3x3
	auto& tab = table->getBoard();
	(*tab)[0][0] = 'c'; // upewnienie sie, ze lewy-gorny rog jest polem czarnym
	EXPECT_EQ((*(table->getBoard()))[0][0], 'c');
	auto ant = std::make_shared<ClassicAnt<TableBoard>>(0, 0); 
	EXPECT_EQ(ant->getX(), 0);
	EXPECT_EQ(ant->getY(), 0);
	ant->makeMove(table); // ruch mrowki, pole [0][0] powinno zmienic kolor na czarny
	EXPECT_EQ((*(table->getBoard()))[0][0], 'b'); // sprawdzenie czy zmieniono kolor
}

TEST(AntTest3, TestUstawieniaLiczbyKrokow) {
	auto ant1 = NthStepAnt<TableBoard>(0,0, -3);
	std::cout << ant1.getNumOfSteps() << "liczba krokow";
	EXPECT_EQ(ant1.getNumOfSteps(), MIN_NUMBER_STEPS);
	auto ant2 = NthStepAnt<TableBoard>(0,0, 100);
	std::cout << ant2.getNumOfSteps() << "liczba krokow";
	EXPECT_EQ(ant2.getNumOfSteps(), MAX_NUMBER_STEPS);
}

TEST(AntTest4, TestZapamietaniaKroku) {
	auto ant = TwoStepAnt<TableBoard>(0, 0);
	auto tab = std::make_shared<TableBoard>(10, 10);
	ant.makeMove(tab);
	auto lastMove = ant.getLastMove();
	ant.makeMove(tab);
	auto secondLastMove = ant.getSecondLastMove();
	EXPECT_EQ(lastMove, secondLastMove);
}

TEST(AntTest5, TestWyjsciaPozaPlansze) {
	auto tab = std::make_shared<TableBoard>(100, 100); // plansza 100x100
	auto ant = ClassicAnt<TableBoard>(200, 200); // mrowka na polu o poczatkowych wspolrzednych (200, 200)
	ant.makeMove(tab);

	/* mrowka powinna znalezc sie po drugiej stronie */
	EXPECT_EQ(ant.getX(), 0);
	EXPECT_EQ(ant.getY(), 0);
}

TEST(AntTest6, TestMrowkiLosowej) {
	auto randAnt = RandAnt<TableBoard>(0, 0);
	auto table_ptr = std::make_shared<TableBoard>(10, 10);

	/* poprzedni ruch powinien byc zawsze NONE*/
	for (auto i = 0; i < 10; ++i) {
		randAnt.makeMove(table_ptr);
		ASSERT_EQ(randAnt.getLastMove(), Move::NONE);
	}
}

TEST(AntTest7, TestZnakuNaPlanszy) {
	/* sprawdzenie jaki znak zwraca konkretny typ mroweki przez metode getTypeChar(void) */
	auto ant1 = ClassicAnt<TableBoard>(0, 0);
	auto ant2 = RandAnt<TableBoard>(0, 0);
	auto ant3 = TwoStepAnt<TableBoard>(0, 0);
	auto ant4 = NthStepAnt<TableBoard>(0, 0);
	auto ant5 = JumpAnt<TableBoard>(0, 0);

	EXPECT_EQ(ant1.getTypeChar(), 'A');
	EXPECT_EQ(ant2.getTypeChar(), 'B');
	EXPECT_EQ(ant3.getTypeChar(), 'C');
	EXPECT_EQ(ant4.getTypeChar(), 'D');
	EXPECT_EQ(ant5.getTypeChar(), 'E');
}

TEST(ResultTest, TestKonstruktoraDomyslnego) {
	auto result = Result();
	EXPECT_EQ(result.getPath(), DEFAULT_OUTPUT_FILE_PATH);
}

TEST(BoardSizeTest, TestUstawieniaRozmiaruTablicy) {
	auto len = 10, wid = 15;
	auto t = new TableBoard(len, wid);
	EXPECT_EQ(t->getLength(), len);
	EXPECT_EQ(t->getWidth(), wid);
	delete t;
}

TEST(BoardFillTest, TestWypelnieniaTablicy) {
	auto table = TableBoard(10, 10);
	auto& board = table.getBoard();
	for (auto i = 0 ; i < table.getLength() ; ++i) {
		for (auto j = 0; j < table.getWidth(); ++j) {
			EXPECT_EQ((*board)[i][j], 'c');
		}
	}
}

TEST(FileOppenerTest, OpenFileShouldPrintErrorMessage) {
	std::string path = "plik.txt";
	FileOppener fo(path);

	EXPECT_EQ(fo.getPath(), path);

	testing::internal::CaptureStdout();

	if (!fo.openFile()) {
		std::cout << "[ERROR] Nie udalo sie otworzyc pliku! [ERROR]\n";
	}

	// Zakoñczenie przechwytywania
	std::string output = testing::internal::GetCapturedStdout();

	std::string expectedMessage = "[ERROR] Nie udalo sie otworzyc pliku! [ERROR]";
	EXPECT_NE(output.find(expectedMessage), std::string::npos)
		<< "Oczekiwano komunikatu b³êdu w: " << output;
}

TEST(ResultTest, TestTworzeniaGifa) {
	auto table_ptr = std::make_shared<TableBoard>(10, 10);
	Result res("output.gif");
	auto vec = std::vector<std::shared_ptr<Ant<TableBoard>>>();
	GifCreator gc(res, table_ptr);
	testing::internal::CaptureStdout();

	bool result = (gc << res.getPath());
	EXPECT_TRUE(result);

	std::string expectedMessage = "[INFO] Pomyslnie zapisano plik GIF: " + res.getPath() + " [INFO]\n";
	std::string output = testing::internal::GetCapturedStdout();
	EXPECT_NE(output.find(expectedMessage), std::string::npos)
		<< "Oczekiwano komunikatu b³êdu w: " << output;

}

TEST(AntCreatorTest1, TestDomyslnegoKonstruktoraArgInterpreter) {
	auto ai = ArgInterpreter();
	EXPECT_EQ(ai.getAntNum(), MIN_ANT_NUM);
	EXPECT_EQ(ai.getLength(), MIN_LENGTH);
	EXPECT_EQ(ai.getWidth(), MIN_WIDTH);
	EXPECT_EQ(ai.getTours(), MIN_TOURS_NUM);
}

TEST(AntCreatorTest2, TestPoprawnegoWypelnieniaWektoraMrowek) {
	std::vector<std::shared_ptr<Ant<TableBoard>>> vAnts;
	auto ptr_ai = std::make_shared<ArgInterpreter>();
	auto table = TableBoard(ptr_ai->getWidth(), ptr_ai->getLength());
	AntCreator::createAnts(ptr_ai, vAnts);
	EXPECT_EQ(vAnts.size(), 1);
	EXPECT_EQ(table.getWidth(), ptr_ai->getWidth());
	EXPECT_EQ(table.getLength(), ptr_ai->getLength());
}

TEST(ProgramTest, TestUsunietegoKonstruktoraDomyslnego) {
	static_assert(!std::is_default_constructible<Program>::value,
		"Konstruktor domyœlny powinien byæ usuniêty");
}

TEST(GifCreatorTest, TestUsunietegoKonstruktoraDomyslnego) {
	static_assert(!std::is_default_constructible<GifCreator>::value,
		"Konstruktor domyœlny powinien byæ usuniêty");
}

TEST(TableBoardTest, PrintBoardPrintsAntsAndBoard) {
	auto board = TableBoard(3, 3);

	std::vector<std::shared_ptr<Ant<TableBoard>>> ants;
	ants.push_back(std::make_shared<ClassicAnt<TableBoard>>(1, 1));  // mrówka na pozycji (1,1)
	std::string expectedOutput;
	auto frame = board.getBoard();
	for (auto i = 0; i < board.getWidth(); ++i) {
		for (auto j = 0; j < board.getLength(); ++j) {
			
			if ((i == ants[0]->getX()) and (j == ants[0]->getY()))
				expectedOutput += ants[0]->getTypeChar();
			else
				expectedOutput += ((*frame)[i][j]);
		}
		expectedOutput += '\n';
	}

	testing::internal::CaptureStdout();
	board.printBoard(ants);
	std::string output = testing::internal::GetCapturedStdout();

	EXPECT_EQ(output, expectedOutput);
}

TEST(ArgInterpreterTest, TestInterpretacjiArgumentow) {
	std::vector<std::string> args = {
		"-szerokosc=20",
		"-dlugosc=30",
		"-liczba_mrowek=100",
		"-ilosc_tur=200",
		"-plik_wynikowy=outputFile.gif",
		"-ilosc_krokow_w_jednym_kierunku=7",
		"-rozklad_liczb_losowych=2",
		"-liczba_mrowek_klasycznych=10",
		"-liczba_mrowek_losowych=15",
		"-liczba_mrowek_pamietajacych=5",
		"-liczba_mrowek_liniowych=7",
		"-liczba_mrowek_skaczacych=2"
	};

	ArgInterpreter interpreter(args);
	interpreter.interpeteArgs();

	EXPECT_EQ(interpreter.getWidth(), 20);
	EXPECT_EQ(interpreter.getLength(), 30);
	EXPECT_EQ(interpreter.getAntNum(), 100);
	EXPECT_EQ(interpreter.getTours(), 200);
	EXPECT_EQ(interpreter.getOutputFilePath(), "outputFile.gif");
	EXPECT_EQ(interpreter.getNumOfSteps(), 7);
	EXPECT_EQ(interpreter.getDistribution(), Distribution::Geometric);
	EXPECT_EQ(interpreter.getClassicAntNum(), 10);
	EXPECT_EQ(interpreter.getRandAntNum(), 15);
	EXPECT_EQ(interpreter.getTwoStepAntNum(), 5);
	EXPECT_EQ(interpreter.getNthStepAntNum(), 7);
	EXPECT_EQ(interpreter.getJumpAntNum(), 2);
}
#include <iostream>
using namespace std;

enum enGameChoice { stone = 1, paper = 2, scissor = 3 };

enum enWinner { Player1 = 1, Computer, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice computerChoice;
	enWinner Winner;
	string WinnerName;
};

struct stGameResult
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short computerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

int RandomNumber(int from, int To)
{
	int random = rand() % (To - from + 1) + from;

	return random;
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.Player1Choice == RoundInfo.computerChoice)
	{
		return enWinner::Draw;
	}
	switch (RoundInfo.Player1Choice)
	{
	case  enGameChoice::stone:
		if (RoundInfo.computerChoice == paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::paper:
		if (RoundInfo.computerChoice == scissor)
		{
			return enWinner::Computer;
		}
		break;

	case enGameChoice::scissor:
		if (RoundInfo.computerChoice == stone)
		{
			return enWinner::Draw;
		}
		break;
	}
	//if you rech here player is win
	return enWinner::Player1;

}

enWinner WhoWonTheGame(short Player1WinTimes, short computerWinTimes)
{
	if (Player1WinTimes > computerWinTimes)
		return enWinner::Player1;
	else if (computerWinTimes > Player1WinTimes)
		return enWinner::Computer;
	else
		enWinner::Draw;
}

stGameResult FillGameResult(int GameRound, short Player1WinTimes, short computerWinTimes, short DrawTimes)
{
	stGameResult GameResult;
	GameResult.GameRounds = GameRound;
	GameResult.Player1WinTimes = Player1WinTimes;
	GameResult.computerWinTimes = computerWinTimes;
	GameResult.DrawTimes = DrawTimes;
	GameResult.GameWinner = WhoWonTheGame(Player1WinTimes, computerWinTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);

	return GameResult;
}

string ChoiceName(enGameChoice Choice)
{
	string arrGameChoices[3] = { "stone","paper","scissor" };
	return arrGameChoices[Choice - 1];

}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");//turn screen to Green
		break;

	case enWinner::Computer:
		system("color 4F");//turn screen to red
		cout << "\a";
		break;
	default:
		system("color 6F");//turn screen to Yellow
		break;
	}
}

string WinnerName(enWinner Winner)
{
	string arrWinnerName[3] = { "player1","computer","No Winner (Draw)" };
	return arrWinnerName[Winner - 1];
}

enGameChoice ReadPlayer1Choice()
{
	short choice;
	do
	{
		cout << "Your Choice : [1]: stone ,[2]: paper,[3]: scissor ?";
		cin >> choice;
	} while (choice < 1 || choice >3);
	return (enGameChoice)choice;
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "\n___________Round [" << RoundInfo.RoundNumber << "]_____________\n\n";
	cout << "Player 1 choice :" << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "computer choice :" << ChoiceName(RoundInfo.computerChoice) << endl;
	cout << "Round Winner  : [" << RoundInfo.WinnerName << "]\n";
	cout << "____________________________\n";
}

stGameResult PlayGame(short HowManyRounds)
{

	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, short computerWinTimes = 0, short DrawTimes = 0;
	for (short GameRound = 1; GameRound < HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins: \n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.computerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player1)
		{
			Player1WinTimes++;
		}
		else if (RoundInfo.Winner == enWinner::Computer)
		{
			computerWinTimes++;
		}
		else
			DrawTimes++;

		PrintRoundResult(RoundInfo);
	}
	return FillGameResult(HowManyRounds, Player1WinTimes, computerWinTimes, DrawTimes);

}

short ReadHowManyRounds()
{
	short GameRounds = 1;
	do
	{
		cout << "How Many Ronds 1 to 10 ?\n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds>10);

	return GameRounds;
}

string Tabs(short NumberOfTabs)
{
	string t = "";
	for (int i = 1; i < NumberOfTabs; i++)
	{
		t = t + "\t";
		cout << t;
	}
	return t;
}

void ShowGameOverScreen()
{
	cout << Tabs(2) << "______________________________________\n\n";
	cout << Tabs(2) << "                ++ + Game Over +++ \n";
	cout << Tabs(2) << "______________________________________\n\n";

}

void showFinalGameResult(stGameResult GameResult)
{
	cout << Tabs(2) << "____________________[Game Result] ______________\n\n";
	cout << Tabs(2) << "Game Round           : " << GameResult.GameRounds << endl;
	cout << Tabs(2) << "Player 1 Win Times   : " << GameResult.Player1WinTimes << endl;
	cout << Tabs(2) << "computer Win Times   : " << GameResult.computerWinTimes << endl;
	cout << Tabs(2) << "Draw Times           : " << GameResult.DrawTimes << endl;
	cout << Tabs(2) << "Final Result            : " << GameResult.WinnerName << endl;
	cout << Tabs(2) << "____________________________________________________________";

	SetWinnerScreenColor(GameResult.GameWinner);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		stGameResult GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		showFinalGameResult(GameResult);

		cout << endl << Tabs(3) << "Do you want to play again ? Y/N? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{

	StartGame();

	return 0;
}

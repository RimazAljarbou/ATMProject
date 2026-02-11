#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
const string ClientsFileName = "Clients.txt";

void ShowTransactionsMenue();
void ShowLoginScreen();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

sClient CurrencClient;

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length()); /* erase() until
		positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to double
	return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	
	return vClients;
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}


bool AccountPinMatch(string PIN, string AccounName)
{
	vector <sClient> vClient = LoadCleintsDataFromFile(ClientsFileName);
	FindClientByAccountNumber(AccounName, vClient, CurrencClient);

	for (sClient Client : vClient)
	{
		if (CurrencClient.AccountNumber == AccounName && CurrencClient.PinCode == PIN)
			return true;
	}
	return false;
}

string ReadAccountname()
{
	string AccountNum = "";
	cout << "\nPlease enter Account Number? ";
	cin >> AccountNum;
	return AccountNum;
}

string ReadPIN()
{
	string Pin = "";
	cout << "\nPlease enter Pin? ";
	cin >> Pin;
	return Pin;
}

void ShowLoginScreen()
{
	bool Valid = false;

	do
	{
		system("cls");
		cout << "===========================================\n";
		cout << "\t\tLogin Screen\n";
		cout << "===========================================\n";
		if (Valid)
		{
			cout << "\nInvalid Username/Password!\n";
		}
		Valid = !AccountPinMatch(ReadPIN(), ReadAccountname());

	} while (Valid);

	ShowTransactionsMenue();
}

void ShowTotalBalances()
{
	cout << "\n_______________________________________________________";
	cout << "\n\t\t\t\t\tCheck Balance Screen.";
	cout <<	"\n_______________________________________________________";
	cout << "\nYour Balance is: " << CurrencClient.AccountBalance;
}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{
	char Answer = 'n';
	cout << "\n\nAre you sure you want perfrom this transaction? y / n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(ClientsFileName, vClients);
				CurrencClient = C;
				cout << "\n\nDone Successfully. New balance is: "
					<< C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	double Amount = 0;
	cout << "\nPlease enter deposit amount? ";
	cin >> Amount;
	DepositBalanceToClientByAccountNumber(CurrencClient.AccountNumber, Amount, vClients);
}

bool ValidWithdrawAmount(int Amount) {

	if (Amount > CurrencClient.AccountBalance) {
		cout << "\nAmount Exceeds Your Balance, make another choice..";
		cout << "\n\nPress any key to go back to Main Menue...";
		system("pause>0");
		return true;
	}
	return false;
}

void ShowNormalWithDrawScreen()
{	
	int Amount = 2;
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	do
	{
		system("cls");
		cout << "\n-----------------------------------\n";
		cout << "\tNormal Withdraw Screen";
		cout << "\n-----------------------------------\n";

		while (Amount % 5 != 0)
		{
			cout << "\nPlease enter withdraw amount? ";
			cin >> Amount;
		}

	} while (ValidWithdrawAmount(Amount));
	
	DepositBalanceToClientByAccountNumber(CurrencClient.AccountNumber, Amount * -1, vClients);
}

int AmountOfQuickWithdraw(int Choice) {
	
	switch (Choice)
	{
	case 1:
	{return 20;}

	case 2:
	{return 50;}
	
	case 3:
	{return 100;}

	case 4:
	{return 200; }

	case 5:
	{return 400; }

	case 6:
	{return 600; }

	case 7:
	{return 800; }

	case 8:
	{return 1000; }

	}
	
}

void ShowQuickWithDrawScreen()
{
	int choice;
	int Amount;
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	do
	{
		system("cls");
		cout << "\n-----------------------------------\n";
		cout << "\t Quick Withdraw Screen";
		cout << "\n-----------------------------------\n";
		cout << "\t[1] 20\t[2] 50\n";
		cout << "\t[3] 100\t[4] 200\n";
		cout << "\t[5] 400\t[6] 600\n";
		cout << "\t[7] 800\t[8] 1000\n";
		cout << "\t[9] Exit";
		cout << "\n-----------------------------------\n";
		cout << "Your Balance is " << CurrencClient.AccountBalance;
		cout << "\nChoose what withdraw from[1] to[8] ? ";
		cin >> choice;
		if (choice == 9)
			ShowTransactionsMenue();
		else
		Amount = AmountOfQuickWithdraw(choice);

	} while (ValidWithdrawAmount(Amount));

	DepositBalanceToClientByAccountNumber(CurrencClient.AccountNumber, Amount * -1, vClients);
}

enum enTransactionsMenueOptions {
	eQuickWithdraw = 1, eNormaWithdraw = 2, eDeposit = 3,
	eCheckBalance = 4, eLogout = 5
};

void GoBackToTransactionsMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowTransactionsMenue();
}

short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}

void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
	case enTransactionsMenueOptions::eQuickWithdraw:
	{
		system("cls");
		ShowQuickWithDrawScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eNormaWithdraw:
	{
		system("cls");
		ShowNormalWithDrawScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenue();
		break;
	}
	case enTransactionsMenueOptions::eCheckBalance:
	{
		system("cls");
		ShowTotalBalances();
		GoBackToTransactionsMenue();
	}
	case enTransactionsMenueOptions::eLogout:
	{
		ShowLoginScreen();
	}
	}
}

void ShowTransactionsMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposite.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "===========================================\n";
	PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}

int main()
{
	ShowLoginScreen();
	system("pause>0");
	return 0;
}
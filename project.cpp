#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<iomanip>

using namespace std;

const string ClientFileName = "Client.txt";

const string UsersFileName = "Users.txt";

void ShowMainMenue(void);
void ShowTransactionScreen(void);
void ShowManageUserScreen(void);
void Login(void);

struct stInfo
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkToDelete = false;
};

struct stUser
{
	string UserName;
	string Password;
	int Permission;
	bool MarkToDelete = false;
};

vector<string> Split(string Line)
{
	short pos = 0;
	string delim = "#//#";
	string sWord = "";
	vector<string> vString;
	while ((pos = Line.find(delim)) != std::string::npos)
	{
		sWord = Line.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		Line.erase(0, pos + delim.length());
	}
	if (Line != "")
	{
		vString.push_back(Line);
	}
	return vString;
}

stInfo ConvertLineToRecord(string Line)
{
	vector<string> vString = Split(Line);
	stInfo Client;
	Client.AccountNumber = vString[0];
	Client.PinCode = vString[1];
	Client.Name = vString[2];
	Client.Phone = vString[3];
	Client.AccountBalance = stod(vString[4]);
	return Client;
}

stUser ConvertUserLineToRecord(string Line)
{
	vector<string> vString = Split(Line);
	stUser User;
	User.UserName = vString[0];
	User.Password = vString[1];
	User.Permission = stoi(vString[2]);
	return User;
}

vector<stInfo> LoadClientDataFromFile(string FileName)
{
	vector<stInfo> vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//Read Mode
	if (MyFile.is_open())
	{
		string Line;
		stInfo Client;
		while (getline(MyFile, Line))
		{
			vClient.push_back(ConvertLineToRecord(Line));
		}
		MyFile.close();
	}
	return vClient;
}

vector<stUser> LoadUsersDataFromFile(string FileName)
{
	vector<stUser> vUser;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//Read Mode
	if (MyFile.is_open())
	{
		string Line;
		stUser User;
		while (getline(MyFile, Line))
		{
			User = ConvertUserLineToRecord(Line);
			vUser.push_back(User);
		}
		MyFile.close();
	}
	return vUser;
}

stUser CurrentUser;

void PrintClientRecord(stInfo& Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(15) << Client.PinCode;
	cout << "| " << left << setw(20) << Client.Name;
	cout << "| " << left << setw(15) << Client.Phone;
	cout << "| " << left << setw(15) << Client.AccountBalance << endl;

}

void PrintUserRecord(stUser& User)
{
	cout << "| " << left << setw(15) << User.UserName;
	cout << "| " << left << setw(15) << User.Password;
	cout << "| " << left << setw(20) << User.Permission << endl;
}

void ShowAccessDenied()
{
	cout << "---------------------------------------\n";
	cout << "Access Denied,\nYou don't Haave Permission,To Do This,\nPlease conact Your Admin.\n";
	cout << "---------------------------------------\n";
}

enum enPermissions
{
	eAll = -1,
	eShowAllClient = 1,
	eAddClient = 2,
	eDeleteClient = 4,
	eUpdateClient = 8,
	eFindClient = 16,
	eTransaction = 32,
	eManageUsers = 64
};

bool CheckAccessPermission(enPermissions Permission)
{
	if (CurrentUser.Permission == enPermissions::eAll)
		return true;

	return ((Permission & CurrentUser.Permission) == Permission);
}

void ShowAllClientData()
{
	if (!CheckAccessPermission(enPermissions::eShowAllClient))
	{
		ShowAccessDenied();
		return;
	}
	vector<stInfo> vClient = LoadClientDataFromFile(ClientFileName);
	cout << "\t\t\tClient List (" << vClient.size() << ") Client(s)." << endl;
	cout << "-------------------------------------------------------------------------------------------\n";
	cout << "| " << left << setw(15) << " Account Number ";
	cout << "| " << left << setw(15) << " Pin Code ";
	cout << "| " << left << setw(20) << " Name ";
	cout << "| " << left << setw(15) << " Phone ";
	cout << "| " << left << setw(15) << " Account Balance ";
	cout << "\n-------------------------------------------------------------------------------------------\n";
	for (stInfo& Client : vClient)
	{
		PrintClientRecord(Client);
	}
	cout << "\n-------------------------------------------------------------------------------------------\n";
}

void ShowAllUsersList()
{
	vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	cout << "\t\t\tUsers List (" << vUsers.size() << ") User(s)." << endl;
	cout << "-------------------------------------------------------------------------------------------\n";
	cout << "| " << left << setw(15) << " User Name ";
	cout << "| " << left << setw(15) << " password ";
	cout << "| " << left << setw(20) << " Permission ";
	cout << "\n-------------------------------------------------------------------------------------------\n";
	for (stUser& User : vUsers)
	{
		PrintUserRecord(User);
	}
	cout << "\n-------------------------------------------------------------------------------------------\n";
}

string ConvertRecordToLine(stInfo& Client)
{
	string Line;
	Line += Client.AccountNumber + "#//#";
	Line += Client.PinCode + "#//#";
	Line += Client.Name + "#//#";
	Line += Client.Phone + "#//#";
	Line += to_string(Client.AccountBalance);
	return Line;
}

string ConvertUserRecordToLine(stUser& User)
{
	string Line;
	Line += User.UserName + "#//#";
	Line += User.Password + "#//#";
	Line += to_string(User.Permission);
	return Line;
}

void AddClientToFile(stInfo& Client)
{
	string RecordToLine = ConvertRecordToLine(Client);
	fstream MyFile;
	MyFile.open(ClientFileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << RecordToLine << endl;
		MyFile.close();
	}
}

void AddUsersToFile(stUser& User)
{
	string RecordToLine = ConvertUserRecordToLine(User);
	fstream MyFile;
	MyFile.open(UsersFileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << RecordToLine << endl;
		MyFile.close();
	}
}

bool IsClientExist(string AccountNumber, vector<stInfo>& vClient, stInfo& Client)
{
	for (stInfo& C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

bool IsUserExist(string UserName, vector<stUser>& vUser, stUser& User)
{
	for (stUser& C : vUser)
	{
		if (C.UserName == UserName)
		{
			User = C;
			return true;
		}
	}
	return false;
}

void AddNewClient()
{
	vector<stInfo> vClients = LoadClientDataFromFile(ClientFileName);
	stInfo NewClient;
	string AddMore;

	do
	{
		system("cls");
		cout << "Adding New Clinet:\n\n";
		cout << "Enter Account Number? ";

		getline(cin >> ws, NewClient.AccountNumber);

		while (IsClientExist(NewClient.AccountNumber, vClients, NewClient))
		{
			cout << "Clinet with [" << NewClient.AccountNumber << "] already exists, Enter anther Account Number? ";
			getline(cin >> ws, NewClient.AccountNumber);
		}

		cout << "Enter Pin Code? ";
		getline(cin, NewClient.PinCode);
		cout << "Enter Name? ";
		getline(cin, NewClient.Name);
		cout << "Enter Phone? ";
		getline(cin, NewClient.Phone);
		cout << "Enter Account Balance? ";
		cin >> NewClient.AccountBalance;
		AddClientToFile(NewClient);
		cout << "Client Added Successfuly, do you want to add more client?(Y/N)? ";
		cin >> AddMore;
	} while (AddMore == "y" || AddMore == "Y");
}

int ReadPermissionToSet()
{
	char Answer = 'n';
	short Permission = 0;
	cout << "\nDo you want to give full access? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		return -1;
	}
	cout << "\nDo you want to give access to : \n";
	cout << "\nShow client list? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eShowAllClient;
	}
	cout << "\nAdd New client? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eAddClient;
	}
	cout << "\nDelete client? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eDeleteClient;
	}
	cout << "\nUpdate client? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eUpdateClient;
	}
	cout << "\nFind client? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eFindClient;
	}
	cout << "\nTransaction client? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eTransaction;
	}
	cout << "\nManage Users? y/n? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permission += enPermissions::eManageUsers;
	}
	return Permission;
}

void AddNewUser()
{
	vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	stUser NewUser;
	string AddMore;

	do
	{
		/*system("cls");*/
		cout << "Adding New User:\n\n";
		cout << "Enter User Name? ";

		getline(cin >> ws, NewUser.UserName);

		while (IsUserExist(NewUser.UserName, vUsers, NewUser))
		{
			cout << "User with [" << NewUser.UserName << "] already exists, Enter anther User Name? ";
			getline(cin >> ws, NewUser.UserName);
		}

		cout << "Password? ";
		getline(cin, NewUser.Password);
		NewUser.Permission = ReadPermissionToSet();
		AddUsersToFile(NewUser);
		cout << "User Added Successfuly, do you want to add more User?(Y/N)? ";
		cin >> AddMore;
	} while (AddMore == "y" || AddMore == "Y");
}

void ShowAddClientScreen()
{
	if (!CheckAccessPermission(enPermissions::eAddClient))
	{
		ShowAccessDenied();
		return;
	}
	cout << "-------------------------------------------\n";
	cout << "\tAdd New Clients Screen\n";
	cout << "-------------------------------------------\n";
	AddNewClient();
}

void ShowAddUserScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tAdd New Users Screen\n";
	cout << "-------------------------------------------\n";
	AddNewUser();
}

bool MarkClientToDelete(string AccountNumber, vector<stInfo>& vClients)
{
	for (stInfo& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkToDelete = true;
			return true;
		}
	}
	return false;
}

bool MarkUserToDelete(string UserName, vector<stUser>& vUsers)
{
	for (stUser& C : vUsers)
	{
		if (C.UserName == UserName)
		{
			C.MarkToDelete = true;
			return true;
		}
	}
	return false;
}

void SaveClientInFile(vector<stInfo>& vClients)
{
	fstream MyFile;
	MyFile.open(ClientFileName, ios::out);
	if (MyFile.is_open())
	{
		for (stInfo& C : vClients)
		{
			if (C.MarkToDelete == false)
			{
				MyFile << ConvertRecordToLine(C) << endl;
			}
		}
		MyFile.close();
	}
}

void SaveUsersInFile(vector<stUser>& vUser)
{
	fstream MyFile;
	MyFile.open(UsersFileName, ios::out);
	if (MyFile.is_open())
	{
		for (stUser& C : vUser)
		{
			if (C.MarkToDelete == false)
			{
				MyFile << ConvertUserRecordToLine(C) << endl;
			}
		}
		MyFile.close();
	}
}

void ShowClientInfo(stInfo& Client)
{
	cout << "\nThe Following Are the Client details:\n";
	cout << "----------------------------------------------------------\n";
	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "Pin Code        : " << Client.PinCode << endl;
	cout << "Name            : " << Client.Name << endl;
	cout << "Phone           : " << Client.Phone << endl;
	cout << "Account Balance : " << to_string(Client.AccountBalance) << endl;
	cout << "----------------------------------------------------------\n";
}

void ShowUserInfo(stUser& User)
{
	cout << "\nThe Following Are the Users details:\n";
	cout << "----------------------------------------------------------\n";
	cout << "User Name  : " << User.UserName << endl;
	cout << "Password   : " << User.Password << endl;
	cout << "Permission : " << User.Permission << endl;
	cout << "----------------------------------------------------------\n";
}

void DeleteClient()
{
	vector<stInfo>vClients = LoadClientDataFromFile(ClientFileName);
	stInfo Client;
	string AccountNumber;
	string Answer = "No";
	cout << "\nPlease Enter Account Number? ";
	getline(cin >> ws, AccountNumber);
	if (IsClientExist(AccountNumber, vClients, Client))
	{
		ShowClientInfo(Client);
		cout << "\nAre You Sure You Want To Delete This Client?(Y/N)? ";
		cin >> Answer;
		if (Answer == "Y" || Answer == "y")
		{
			MarkClientToDelete(AccountNumber, vClients);
			SaveClientInFile(vClients);
			cout << "\nClient Deleted Succesfuly.\n";
		}
		return;
	}

	cout << "\nClient with Account Number [" << AccountNumber << "] is not found!\n";

}

void DeleteUser()
{
	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);
	stUser User;
	string UserName;
	string Answer = "No";
	cout << "\nPlease Enter User Name? ";
	getline(cin >> ws, UserName);
	if (IsUserExist(UserName, vUsers, User))
	{
		ShowUserInfo(User);
		cout << "\nAre You Sure You Want To Delete This User?(Y/N)? ";
		cin >> Answer;
		if (User.UserName == "Admin")
		{
			cout << "Admin can't be deleted!\n";
			return;
		}
		if (Answer == "Y" || Answer == "y")
		{
			MarkUserToDelete(UserName, vUsers);
			SaveUsersInFile(vUsers);
			cout << "\nUser Deleted Succesfuly.\n";
		}
		return;
	}

	cout << "\nUser with User Name [" << UserName << "] is not found!\n";

}

void ShowDeleteClientScreen()
{
	if (!CheckAccessPermission(enPermissions::eDeleteClient))
	{
		ShowAccessDenied();
		return;
	}
	cout << "-------------------------------------------\n";
	cout << "\tDelete New Clients Screen\n";
	cout << "-------------------------------------------\n";
	DeleteClient();
}

void ShowDeleteUserScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tDelete New Users Screen\n";
	cout << "-------------------------------------------\n";
	DeleteUser();
}

bool Update(string AccountNumber, vector<stInfo>& vClients)
{
	for (stInfo& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			cout << "\nEnter PinCode? ";
			getline(cin >> ws, C.PinCode);
			cout << "Enter Name? ";
			getline(cin, C.Name);
			cout << "Enter Phone? ";
			getline(cin, C.Phone);
			cout << "Enter Account Balance? ";
			cin >> C.AccountBalance;
			return true;
		}
	}
	return false;
}

bool UpdateUser(string UserName, vector<stUser>& vUser)
{
	for (stUser& C : vUser)
	{
		if (C.UserName == UserName)
		{
			cout << "\nEnter Password? ";
			getline(cin >> ws, C.Password);
			C.Permission = ReadPermissionToSet();
			return true;
		}
	}
	return false;
}

void UpdateClientInfo()
{
	vector<stInfo> vClients = LoadClientDataFromFile(ClientFileName);
	stInfo Client;
	string AccountNumber;
	string Answer = "No";
	cout << "\nPlease enter Account Number? ";
	getline(cin >> ws, AccountNumber);
	if (IsClientExist(AccountNumber, vClients, Client))
	{
		ShowClientInfo(Client);
		cout << "\nAre you sure you want update this client?(Y/N)? ";
		cin >> Answer;
		if (Answer == "Y" || Answer == "y")
		{
			Update(AccountNumber, vClients);
			SaveClientInFile(vClients);
			cout << "\nClient Update Succesfly.\n";
		}
		return;
	}
	cout << "\nClient with Account Number [" << AccountNumber << "] is not found!\n";

}

void UpdateUserInfo()
{
	vector<stUser> vUser = LoadUsersDataFromFile(UsersFileName);
	stUser User;
	string UserName;
	string Answer = "No";
	cout << "\nPlease enter UserName? ";
	getline(cin >> ws, UserName);
	if (IsUserExist(UserName, vUser, User))
	{
		ShowUserInfo(User);
		cout << "\nAre you sure you want update this User?(Y/N)? ";
		cin >> Answer;
		if (Answer == "Y" || Answer == "y")
		{
			UpdateUser(UserName, vUser);
			SaveUsersInFile(vUser);
			cout << "\nUser Update Succesfly.\n";
		}
		return;
	}
	cout << "\nUser with User Name [" << UserName << "] is not found!\n";

}

void ShowUpdateScreen()
{
	if (!CheckAccessPermission(enPermissions::eUpdateClient))
	{
		ShowAccessDenied();
		return;
	}
	cout << "-------------------------------------------\n";
	cout << "\tUpdate Clients Screen\n";
	cout << "-------------------------------------------\n";
	UpdateClientInfo();
}

void ShowUpdateUserScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tUpdate Users Screen\n";
	cout << "-------------------------------------------\n";
	UpdateUserInfo();
}

void FindClientInFile()
{
	vector<stInfo>vClients = LoadClientDataFromFile(ClientFileName);
	string AccountNumber;
	stInfo Client;
	cout << "\nPlease Enter Account Number? ";
	getline(cin >> ws, AccountNumber);
	if (IsClientExist(AccountNumber, vClients, Client))
	{
		ShowClientInfo(Client);
		return;
	}

	cout << "\nClient With Account Number [" << AccountNumber << "] is not found!\n";

}

void FindUserInFile()
{
	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);
	string UserName;
	stUser User;
	cout << "\nPlease Enter User? ";
	getline(cin >> ws, UserName);
	if (IsUserExist(UserName, vUsers, User))
	{
		ShowUserInfo(User);
		return;
	}

	cout << "\nUser With User Name [" << UserName << "] is not found!\n";

}

void ShowFindScreen()
{
	if (!CheckAccessPermission(enPermissions::eFindClient))
	{
		ShowAccessDenied();
		return;
	}
	cout << "-------------------------------------------\n";
	cout << "\tUpdate Clients Screen\n";
	cout << "-------------------------------------------\n";
	FindClientInFile();
}

void ShowFindUserScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tUpdate Users Screen\n";
	cout << "-------------------------------------------\n";
	FindUserInFile();
}

void ShowLogoutScreen()
{
	Login();
}

string ReadAccountNumber()
{
	string AccountNumber;
	cout << "\nPlease enter AccountNumber? ";
	getline(cin >> ws, AccountNumber);
	return AccountNumber;
}

bool ConfirmTransactionChoies(vector<stInfo>& vClients, string AccountNumber, double& Amount)
{
	char Answer = 'y';
	cout << "\nAre you sure you want to perform this transaction?(Y/N)? ";
	cin >> Answer;
	if (Answer == 'Y' || Answer == 'y')
	{
		for (stInfo& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				cout << "\nDone successfully, New Balance is: " << C.AccountBalance << endl;
				return true;
			}
		}
	}
	return false;
}

void ShowDepositScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tDeposit Screen\n";
	cout << "-------------------------------------------\n";
	stInfo Client;
	vector<stInfo> vClients = LoadClientDataFromFile(ClientFileName);
	string AccountNumner = ReadAccountNumber();

	while (!IsClientExist(AccountNumner, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumner << "] does not exist.\n";
		AccountNumner = ReadAccountNumber();
	}
	ShowClientInfo(Client);
	double Amount = 0;
	cout << "Please enter Deposit amount? ";
	cin >> Amount;
	ConfirmTransactionChoies(vClients, AccountNumner, Amount);
	SaveClientInFile(vClients);
}

void ShowWithdrawScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tWithdraw Screen\n";
	cout << "-------------------------------------------\n";
	stInfo Client;
	vector<stInfo> vClients = LoadClientDataFromFile(ClientFileName);
	string AccountNumner = ReadAccountNumber();
	while (!IsClientExist(AccountNumner, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumner << "] does not exist.\n";
		AccountNumner = ReadAccountNumber();
	}
	ShowClientInfo(Client);
	double Amount = 0;
	cout << "Please enter withdraw amount? ";
	cin >> Amount;
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the blance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter withdraw amount? ";
		cin >> Amount;
	}
	Amount *= -1;
	ConfirmTransactionChoies(vClients, AccountNumner, Amount);
	SaveClientInFile(vClients);
}

void PrintTotalBalance(vector<stInfo>& vClients)
{
	double TotalBalance = 0;
	for (stInfo& C : vClients)
	{
		TotalBalance += C.AccountBalance;
	}
	cout << "\n\t\t\tTotal Balance = " << TotalBalance << endl;
}

void PrintClientCard(stInfo& Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(20) << Client.Name;
	cout << "| " << left << setw(15) << Client.AccountBalance << endl;

}

void ShowTotalBalances()
{
	vector<stInfo> vClient = LoadClientDataFromFile(ClientFileName);
	cout << "\t\t\tClient List (" << vClient.size() << ") Client(s)." << endl;
	cout << "-------------------------------------------------------------------------------------------\n";
	cout << "|" << left << setw(15) << " Account Number ";
	cout << "| " << left << setw(20) << " Name ";
	cout << "| " << left << setw(15) << " Account Balance ";
	cout << "\n-------------------------------------------------------------------------------------------\n";
	for (stInfo& Client : vClient)
	{
		PrintClientCard(Client);
	}
	cout << "\n-------------------------------------------------------------------------------------------\n";
	PrintTotalBalance(vClient);
}

enum TransactonChoies
{
	enDeposit = 1,
	enWithdraw = 2,
	enTotalBalances = 3,
	enMainMenue = 4
};

enum enManageUser
{
	eListUsers = 1,
	eAddUser = 2,
	eDeleteUser = 3,
	eUpdateUser = 4,
	eFindUser = 5,
	eMainMenue = 6
};

short ReadTransactionNumber()
{
	short Number;
	cout << "Choose what do you want to do? [1 to 4]? ";
	cin >> Number;
	return Number;
}

short ReadManageUserNumber()
{
	short Number;
	cout << "Choose what do you want to do? [1 to 6]? ";
	cin >> Number;
	return Number;
}

void BackToTransactionScreen()
{
	cout << "\nPress any key to go back to Transaction Menue\n";
	system("pause>0");
	ShowTransactionScreen();
}

void BackToManageUserScreen()
{
	cout << "\nPress any key to go back to Manage User Menue\n";
	system("pause>0");
	ShowManageUserScreen();
}

void PreformYourTransaction(TransactonChoies Ch)
{

	switch (Ch)
	{
	case TransactonChoies::enDeposit:
		system("cls");
		ShowDepositScreen();
		BackToTransactionScreen();
		break;
	case TransactonChoies::enWithdraw:
		system("cls");
		ShowWithdrawScreen();
		BackToTransactionScreen();
		break;
	case TransactonChoies::enTotalBalances:
		system("cls");
		ShowTotalBalances();
		BackToTransactionScreen();
		break;
	case TransactonChoies::enMainMenue:
		ShowMainMenue();
		break;
	}

}

void PreformManageUserChoice(enManageUser Ch)
{
	switch (Ch)
	{
	case enManageUser::eListUsers:
		system("cls");
		ShowAllUsersList();
		BackToManageUserScreen();
		break;
	case enManageUser::eAddUser:
		system("cls");
		ShowAddUserScreen();
		BackToManageUserScreen();
		break;
	case enManageUser::eDeleteUser:
		system("cls");
		ShowDeleteClientScreen();
		BackToManageUserScreen();
		break;
	case enManageUser::eUpdateUser:
		ShowUpdateUserScreen();
		BackToManageUserScreen();
		break;
	case enManageUser::eFindUser:
		ShowFindUserScreen();
		BackToManageUserScreen();
		break;
	case enManageUser::eMainMenue:
		ShowMainMenue();
		break;
	}

}

void ShowTransactionScreen()
{
	if (!CheckAccessPermission(enPermissions::eTransaction))
	{
		ShowAccessDenied();
		return;
	}
	system("cls");
	cout << "===========================================================\n";
	cout << "\t\tTransaction Menue Screen\n";
	cout << "===========================================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================================\n";
	PreformYourTransaction((TransactonChoies)ReadTransactionNumber());
}

void ShowManageUserScreen()
{
	if (!CheckAccessPermission(enPermissions::eManageUsers))
	{
		ShowAccessDenied();
		return;
	}
	system("cls");
	cout << "===========================================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "===========================================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New Users.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "===========================================================\n";
	PreformManageUserChoice((enManageUser)ReadManageUserNumber());
}

enum enOperation
{
	ShowClient = 1,
	AddClient = 2,
	DeleteClientList = 3,
	UpdateClient = 4,
	FindClient = 5,
	Transaction = 6,
	ManageUser = 7,
	Logout = 8,
	Exit = 9
};

short ReadOperationNumber()
{
	short Number;
	cout << "Choose what do you want to do? [1 to 9]? ";
	cin >> Number;
	return Number;
}

void BackToMainMenue()
{
	cout << "\nPress any key to go back to main Menue\n";
	system("pause>0");
	ShowMainMenue();
}

void ShowExitScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tExit Program -)\n";
	cout << "-------------------------------------------\n";
	system("pause->");
}

void PreformYourMainTask(enOperation Op)
{
	switch (Op)
	{
	case enOperation::ShowClient:
		system("cls");
		ShowAllClientData();
		BackToMainMenue();
		break;
	case enOperation::AddClient:
		system("cls");
		ShowAddClientScreen();
		BackToMainMenue();
		break;
	case enOperation::DeleteClientList:
		system("cls");
		ShowDeleteClientScreen();
		BackToMainMenue();
		break;
	case enOperation::UpdateClient:
		system("cls");
		ShowUpdateScreen();
		BackToMainMenue();
		break;
	case enOperation::FindClient:
		system("cls");
		ShowFindScreen();
		BackToMainMenue();
		break;
	case enOperation::Transaction:
		system("cls");
		ShowTransactionScreen();
		break;
	case enOperation::ManageUser:
		system("cls");
		ShowManageUserScreen();
		break;
	case enOperation::Logout:
		system("cls");
		ShowLogoutScreen();
		break;
	case enOperation::Exit:
		system("cls");
		ShowExitScreen();
		break;
	}

}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Clients.\n";
	cout << "\t[6] Transaction.\n";
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "\t[9] Exit.\n";
	cout << "===========================================================\n";
	PreformYourMainTask((enOperation)ReadOperationNumber());
}

bool IsUserWithUserNameAndPasswordExist(string UserName, string Password, stUser& User)
{
	vector<stUser>vUsers = LoadUsersDataFromFile(UsersFileName);
	for (stUser& U : vUsers)
	{
		if (U.UserName == UserName && U.Password == Password)
		{
			User = U;
			return true;
		}
	}
	return false;
}

bool FindUserLogin(string UserName, string Password)
{
	if (IsUserWithUserNameAndPasswordExist(UserName, Password, CurrentUser))
		return true;
	else
		return false;
}

void ShowLoginScreen()
{
	cout << "-------------------------------------------\n";
	cout << "\tLogin Screen\n";
	cout << "-------------------------------------------\n";
}

void Login()
{
	string UserName, Password;
	bool LoginFaild = false;
	do
	{
		system("cls");
		ShowLoginScreen();
		if (LoginFaild)
		{
			cout << "Invalid Username/Password!\n";
		}
		cout << "Enter Username? ";
		getline(cin >> ws, UserName);
		cout << "Enter Password? ";
		getline(cin, Password);
		LoginFaild = !FindUserLogin(UserName, Password);
	} while (LoginFaild);
	ShowMainMenue();
}



int main()
{
	Login();
	return 0;
}
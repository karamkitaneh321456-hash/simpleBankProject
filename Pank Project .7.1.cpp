#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<cmath>
#include<fstream>
using namespace std;
enum EnClient { ClientList = 1, AddNewClient = 2, DeleteClient1 = 3, UpdateClient1 = 4, FindClient = 5, Exit = 6 };

struct stClientData {
	string AccountNumber="";
	string PinCode = "";
	string ClientName = "";
	string Phone = "";
	double BalanceNumber = 0;
	bool MarktoDelete = false;

};

string FileName = "MyFile.txt";

vector <string> SplitString(string S, string seprator = "#//#") {
	short pos = 0;
	vector <string>vWord;
	string Word = "";
	while ((pos = S.find(seprator)) != std::string::npos) {
      
		Word = S.substr(0, pos);
		if (Word != "") {

			vWord.push_back(Word);
		}

		S.erase(0, pos + seprator.length());

	}
	if (S != "") {

		vWord.push_back(S);
	}
	return vWord;
}

stClientData uploadDataClient(string S) {
	vector <string>vWord = SplitString(S,"#//#");
	stClientData Person;

	Person.AccountNumber = vWord[0];
	Person.PinCode = vWord[1];
	Person.ClientName = vWord[2];
	Person.Phone = vWord[3];
	Person.BalanceNumber = stod(vWord[4]);

	return Person;

}

vector<stClientData> loadDataclientFromFiletoVector() {
	fstream MyFile;

	vector<stClientData>vData;
	MyFile.open(FileName, ios::in );
	if (MyFile.is_open()) {
		string line = "";
		stClientData Client;
		while (getline(MyFile, line)) {
			Client = uploadDataClient(line);
			vData.push_back(Client);

		}



		}


	
	return vData;


}

string ReadAccountNumber() {
	string AccountNumber="";
	cout << "Please Enter Account Number: ";
	cin >> AccountNumber;
	return AccountNumber;
}

void PrintClientCard(string AccountNumber,vector<stClientData> vClient) {
	cout << "The Following Are The Client Details: " << endl;
	cout << "\n___________________________________" << endl;
	for (stClientData& Data : vClient) {
		if (Data.AccountNumber == AccountNumber) {
			cout << "\nAccount Number: " << Data.AccountNumber;
			cout << "\nPin Code      : " << Data.PinCode;
			cout << "\nName          : " << Data.ClientName;
			cout << "\nPhone Number  : " << Data.Phone;
			cout << "\nBalance Number: " << Data.BalanceNumber;
			cout << "\n___________________________________" << endl;
			break;
		}


	}


}

bool IsClientFound(string AccountNumber, vector<stClientData>&vClient) {
	for (stClientData& Data : vClient) {
		if (Data.AccountNumber == AccountNumber) {
			return true;
	 }


	}
	
	return false;
}

EnClient ChoiceNumberProccess(short Choice) {

	switch (Choice) {
	case 1:
		return EnClient::ClientList;
	case 2:
		return EnClient::AddNewClient;
	case 3:
		return EnClient::DeleteClient1;
	case 4:
		return EnClient::UpdateClient1;
	case 5:
		return EnClient::FindClient;
	case 6:
		return EnClient::Exit;
	default:
		cout << "wrong Input!";
		return EnClient::Exit;
			
	}


}

void MarkToDelete(string AccountNumber, vector<stClientData>& vClient) {

	for (stClientData& Client : vClient) {
		if (Client.AccountNumber==AccountNumber) {
			Client.MarktoDelete = true;
			break;
		}
		

	}


}

string RecordClientDataInLine(stClientData Client,string Sep="#//#") {
	string S = "";
	S += Client.AccountNumber+ Sep;
	S += Client.PinCode + Sep;
	S += Client.ClientName + Sep;
	S += Client.Phone + Sep;
	S +=to_string( Client.BalanceNumber) + Sep;

	return S;
}

vector <stClientData> DeleteAndUpdateAndAddClientFromFile( vector<stClientData> vClient) {
	fstream My_File;
    
	My_File.open(FileName, ios::out);

	if (My_File.is_open()) {
		
		for (stClientData& sClient : vClient) {
			if (sClient.MarktoDelete == false) {
               string line= RecordClientDataInLine(sClient);
				My_File << line << endl;

		  }

		}
		My_File.close();

	}
	return vClient;
}

void AddNewClients( vector<stClientData>& vClient) {
	string AccountNumber = ReadAccountNumber();
	while (IsClientFound(AccountNumber, vClient)) {

		cout << "\nThe Client [" << AccountNumber << "] Already Exsist :) Enter Another Account Number? ";
		getline(cin >> ws, AccountNumber);
		
			
			
	} 
	
		stClientData C;

			C.AccountNumber = AccountNumber;
			cout << "\n\nPin Code? ";
			getline(cin >> ws, C.PinCode);
			cout << "ClientName? ";
			getline(cin, C.ClientName);
			cout << "Phone Number? ";
			getline(cin, C.Phone);
			cout << "Balance  Number? ";
			cin >> C.BalanceNumber;

			vClient.push_back(C);

			
		

			
	
}

bool UpdateClient(vector <stClientData>& vClient,string AccountNumber) {
	
	
		for (stClientData& C : vClient) {
			if (C.AccountNumber == AccountNumber) {

				C.AccountNumber = AccountNumber;
				cout << "\n\nPin Code? ";
				getline(cin >> ws, C.PinCode);
				cout << "ClientName? ";
				getline(cin, C.ClientName);
				cout << "Phone Number? ";
				getline(cin, C.Phone);
				cout << "Balance  Number? ";
				cin >> C.BalanceNumber;
				return true;

			}
			

	}
		return false;
	
	


}

void PrintClientRecord(stClientData Client) {
	cout << "| " << setw(15) << left << Client.AccountNumber ;
	cout << "| " << setw(10) << left << Client.PinCode ;
	cout << "| " << setw(40) << left << Client.ClientName;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.BalanceNumber;



}

void ShowClientsList( vector <stClientData> vClient) {
	cout  << "\t\t\t\tClient List(" << vClient.size() << ") Client(s)";
	cout << "\n_________________________________________________________________________________________________\n";
	cout << "| " << setw(15) << "AccountNumber";
	cout << "| " << setw(10) << "Pin Code";
	cout << "| " << setw(40) << "Client Name";
	cout << "| " << setw(12) << "Phone";
	cout << "| " << setw(12) << "Balance";
	cout << "\n_________________________________________________________________________________________________\n";
	for (stClientData& C : vClient) {
		PrintClientRecord(C);
		cout << endl;
	}

}

void gotomenue() {
cout << "Press Any Key To Go Back To Main Menue...";
	system("pause>0");
	system("cls");
}

void FinalScreen() {
	

	cout << "------------------------------------------\n";
	cout << setw(30) << " Main Menue Screen \n";
	cout << "------------------------------------------\n------------------------------------------\n";
	cout << left << setw(13) << "[1] Show Client List." << endl;
	cout << left << setw(13) << "[2] Add New Client." << endl;
	cout << left << setw(13) << "[3] Delete Client." << endl;
	cout << left << setw(13) << "[4] Update Client info." << endl;
	cout << left << setw(13) << "[5] Find Client." << endl;
	cout << left << setw(13) << "[6] Exit." << endl;
	cout << "------------------------------------------\n------------------------------------------\n";


}


short YourChoice() {
	short Ch;
	cout << "Choice What Do You Want To Do? [1 to 6]? ";
	cin >> Ch;
	return Ch;
}

bool DeleteClient(vector<stClientData>& vClient) {
	
		system("cls");
		cout << "_____________________________\n" << setw(8) << "Delete Client Screen\n_____________________________\n\n";
	string AccountNumber = ReadAccountNumber();
	char c;
	if (IsClientFound(AccountNumber, vClient)) {

		MarkToDelete(AccountNumber, vClient);
		PrintClientCard(AccountNumber, vClient);
		cout << "\nAre You Sure Do You Want To Delete This Client?y/n? ";
		cin >> c;
		if (tolower(c) == 'y') {
			DeleteAndUpdateAndAddClientFromFile(vClient);
			cout << "\n\nClient Deleted Successfully" << endl;

			return true;
		}
		else {
        cout << "Client With Account Number (" << AccountNumber << ") Is Not Found!@";
	     return false;
		}
		
	}
	

}

bool UpdateClientfromFile(vector<stClientData>& vClient) {
	system("cls");
	cout << "_____________________________\n" << setw(8) << "Update Client Screen\n_____________________________\n\n";

	char c;
	string AccountNumber = ReadAccountNumber();
	
	if (UpdateClient(vClient, AccountNumber)) {
			cout << "\nAre You Sure Do You Want To Update This Client?y/n? ";
	        cin >> c;
if ((tolower(c) == 'y')) {

		DeleteAndUpdateAndAddClientFromFile(vClient);
        cout << "\n\nClient Updated Successfully" << endl;
		return true;
	}

	}
	else {
		cout << "Client With Account Number (" << AccountNumber << ") Is Not Found!@";
		return false;
	}
	

	
	
	

	



}


void AddClientToFile(vector<stClientData>& vClient) {
	system("cls");
	cout << "_____________________________\n" << setw(8) << "Add New Client Screen\n_____________________________\n\n";
	char c;
	do {
     AddNewClients(vClient);
	 DeleteAndUpdateAndAddClientFromFile(vClient);

	 cout << "\nClient Added Successfully, Do You Want To Add More Clients? y/n?";
	 cin >> c;

	} while (tolower(c) == 'y');
	


}
	

void FindClientfromAccountNumber(vector<stClientData> vClient) {
	system("cls");
	cout << "_____________________________\n" << setw(8) << "Find Client Screen\n_____________________________\n\n";
	string AccountNumber = ReadAccountNumber();
	if (IsClientFound(AccountNumber, vClient)) {

		PrintClientCard(AccountNumber, vClient);
	}
	else {
		cout << "Client With Account Number (" << AccountNumber << ") Is Not Found!@";

	}
	

}

void EndProgram() {
	cout << "===================================\n" << "\tEnd Program :)\n===================================\n";
}

void StartProgram() {
	vector<stClientData> vClient = loadDataclientFromFiletoVector();
	do {
		FinalScreen();
		short Ch = YourChoice();
		EnClient choice = ChoiceNumberProccess(Ch);

		switch (choice) {
		case EnClient::ClientList:
			system("cls");
			ShowClientsList(vClient);
			gotomenue();
			break;
		case EnClient::AddNewClient:
			AddClientToFile(vClient);
			gotomenue();
			break;
		case EnClient::DeleteClient1:
			DeleteClient(vClient);
			
			gotomenue();
			break;
		case EnClient::UpdateClient1:
			UpdateClientfromFile(vClient);
			gotomenue();
			break;
		case EnClient::FindClient:
			FindClientfromAccountNumber(vClient);
			gotomenue();
			break;
		case EnClient::Exit:

			system("cls");

			EndProgram();

			return;
		default:
			cout << "Wrong Input!" << endl;
			gotomenue();
		}

	} while (true);


	system("cls");

	EndProgram();


}

int main() {

	StartProgram();

	return 0;
}


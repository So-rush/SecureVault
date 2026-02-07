#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ================= GLOBAL VARIABLES =================
string masterPassword;
string enteredPassword;

string website;
string username;
string password;

// Encryption key (DO NOT CHANGE after saving passwords)
char SECRET_KEY = 'R';

// ================= ENCRYPT / DECRYPT =================
string encryptDecrypt(string data)
{
    for (int i = 0; i < data.length(); i++)
    {
        data[i] = data[i] ^ SECRET_KEY;
    }
    return data;
}

int main()
{
    ifstream inFile;
    ofstream outFile;

    // ================= MASTER PASSWORD SETUP =================
    inFile.open("master.txt");

    if (!inFile) // file does NOT exist
    {
        cout << "No master password found." << endl;
        cout << "Set your master password: ";
        cin >> masterPassword;

        outFile.open("master.txt");
        outFile << masterPassword;
        outFile.close();

        cout << "Master password set successfully!" << endl
             << endl;
    }
    else
    {
        inFile >> masterPassword;
        inFile.close();
    }

    // ================= VERIFY MASTER PASSWORD =================
    cout << "Enter master password to continue: ";
    cin >> enteredPassword;

    if (enteredPassword != masterPassword)
    {
        cout << "Wrong password. Access denied!" << endl;
        return 0;
    }

    cout << "Access granted!" << endl
         << endl;

    // ================= MENU LOOP =================
    int choice;

    do
    {
        cout << "===== SecureVault =====" << endl;
        cout << "1. Add Password" << endl;
        cout << "2. View Passwords" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            ofstream vaultFile("vault.txt", ios::app);

            cout << "Enter website: ";
            cin >> website;

            cout << "Enter username: ";
            cin >> username;

            cout << "Enter password: ";
            cin >> password;

            string encryptedPassword = encryptDecrypt(password);

            vaultFile << website << " "
                      << username << " "
                      << encryptedPassword << endl;

            vaultFile.close();

            cout << "Password saved securely!" << endl
                 << endl;
        }
        else if (choice == 2)
        {
            ifstream vaultFile("vault.txt");

            if (!vaultFile)
            {
                cout << "No passwords saved yet!" << endl
                     << endl;
                continue;
            }

            cout << endl
                 << "Saved Passwords:" << endl;
            cout << "----------------------" << endl;

            while (vaultFile >> website >> username >> password)
            {
                cout << "Website  : " << website << endl;
                cout << "Username : " << username << endl;
                cout << "Password : " << encryptDecrypt(password) << endl;
                cout << "----------------------" << endl;
            }

            vaultFile.close();
            cout << endl;
        }
        else if (choice == 3)
        {
            cout << "Goodbye! " << endl;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 3);

    return 0;
}
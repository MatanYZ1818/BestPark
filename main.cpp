#include <iostream>
using namespace std;

int main() {
	const char* menu =
		"Best Park options:\n"
		"[1] Add a visitor to the park\n"
		"[2] Add a ride to the park\n"
		"[3] Add a commercial facility to the park\n"
		"[4] Operate a ride\n"
		"[5] Add a visitor to a ride's queue\n"
		"[6] Compare the queues of two rides\n"
		"[7] Make a purchase at a commercial facility\n"
		"[8] Display park information\n"
		"[0] Exit";
	cout << menu << "\n Choice: " << endl;
	int choice;
	cin >> choice;
}

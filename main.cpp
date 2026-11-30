#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Activity {
    char id;
    string name;
    int start;
    int finish;
};

void printTime(int minutes) {
    cout << setfill('0') << setw(2) << minutes / 60
         << ":" << setw(2) << minutes % 60 << setfill(' ');
}

void printActivity(Activity a) {
    cout << a.id << " - " << a.name << " (";
    printTime(a.start);
    cout << " - ";
    printTime(a.finish);
    cout << ")" << endl;
}

bool checkData(Activity a[], int n) {
    if (n < 0 || n > 100) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        if (a[i].start < 0 || a[i].start >= 1440 ||
            a[i].finish < 0 || a[i].finish >= 1440 ||
            a[i].finish <= a[i].start) {
            return false;
        }
    }

    return true;
}

void sortActivities(Activity a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool needSwap = false;

            if (a[j].finish > a[j + 1].finish) {
                needSwap = true;
            } else if (a[j].finish == a[j + 1].finish &&
                       a[j].start > a[j + 1].start) {
                needSwap = true;
            }

            if (needSwap) {
                Activity temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void runTestCase(string testName, Activity a[], int n, bool expectValid) {
    cout << "\n---------------------------------------\n";
    cout << testName << endl;

    if (!checkData(a, n)) {
        cout << "Tu choi du lieu khong hop le." << endl;

        if (!expectValid) {
            cout << "Ket qua: DAT YEU CAU KIEM THU." << endl;
        } else {
            cout << "Ket qua: KHONG DAT YEU CAU KIEM THU." << endl;
        }
        return;
    }

    if (!expectValid) {
        cout << "Du lieu dang le ra phai bi tu choi." << endl;
        cout << "Ket qua: KHONG DAT YEU CAU KIEM THU." << endl;
        return;
    }

    if (n == 0) {
        cout << "Danh sach rong." << endl;
        cout << "Tong so luot kiem tra duoc chon: 0" << endl;
        cout << "Ket qua: DAT YEU CAU KIEM THU." << endl;
        return;
    }

    sortActivities(a, n);

    cout << "\nDanh sach sau khi sap xep:\n";
    for (int i = 0; i < n; i++) {
        printActivity(a[i]);
    }

    bool selected[100] = {false};
    int last_finish = -1;
    int count = 0;

    cout << "\nDanh sach cong viec duoc chon:\n";
    for (int i = 0; i < n; i++) {
        if (a[i].start >= last_finish) {
            printActivity(a[i]);
            selected[i] = true;
            last_finish = a[i].finish;
            count++;
        }
    }

    cout << "\nDanh sach cong viec bi bo qua:\n";
    bool hasSkipped = false;

    for (int i = 0; i < n; i++) {
        if (!selected[i]) {
            printActivity(a[i]);
            hasSkipped = true;
        }
    }

    if (!hasSkipped) {
        cout << "Khong co cong viec bi bo qua." << endl;
    }

    cout << "\nTong so luot kiem tra duoc chon: " << count << endl;
    cout << "Ket qua: DAT YEU CAU KIEM THU." << endl;
}

int main() {
    Activity test1[] = {
        {'A', "Kiem tra may nen", 480, 540},
        {'B', "Kiem tra may phat", 510, 600},
        {'C', "Kiem tra bom nuoc", 540, 585},
        {'D', "Kiem tra dieu hoa", 570, 660},
        {'E', "Kiem tra quat hut", 585, 630},
        {'F', "Kiem tra cam bien", 630, 675},
        {'G', "Kiem tra tu dien", 660, 720},
        {'H', "Kiem tra van ap luc", 675, 720}
    };
    int n1 = sizeof(test1) / sizeof(test1[0]);

    Activity test2[] = {
        {'A', "Cong viec 1", 480, 540},
        {'B', "Cong viec 2", 540, 600}
    };
    int n2 = sizeof(test2) / sizeof(test2[0]);

    Activity test3[] = {
        {'A', "Cong viec 1", 480, 600},
        {'B', "Cong viec 2", 540, 600}
    };
    int n3 = sizeof(test3) / sizeof(test3[0]);

    Activity test4[1];
    int n4 = 0;

    Activity test5[] = {
        {'A', "Cong viec khong hop le", 480, 480}
    };
    int n5 = sizeof(test5) / sizeof(test5[0]);

    cout << "CHUONG TRINH KIEM THU THUAT TOAN THAM LAM\n";

    runTestCase("TC01 - Du lieu mau 8 cong viec", test1, n1, true);
    runTestCase("TC02 - Hai cong viec lien ke", test2, n2, true);
    runTestCase("TC03 - Hai cong viec cung gio ket thuc", test3, n3, true);
    runTestCase("TC04 - Danh sach rong", test4, n4, true);
    runTestCase("TC05 - finish <= start", test5, n5, false);

    return 0;
}

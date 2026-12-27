#include <jni.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;

int number1 = 0;
int number2 = 0;
int minNumber = 1;
int maxNumber = 100;
int jan = 7;
int talash = 0;
int record100 = 1000;
int record1000 = 1000;
int mode = 1;
bool bazi_tamam = false;
string masir_file = "";

string payam_natije = "";
string payam_ghalb = "";
string payam_record = "";

void bar_gozari_record() {
    ifstream fileIn(masir_file);
    if (fileIn.is_open()) {
        fileIn >> record100 >> record1000;
        fileIn.close();
    }
    payam_record = "رکورد (1-100): " + to_string(record100) + " | رکورد (1-1000): " + to_string(record1000);
}

void sakht_ghalb() {
    payam_ghalb = "";
    for (int i = 0; i < jan; i++) {
        payam_ghalb += "❤️";
    }
    if (jan <= 0) {
        payam_ghalb = "💔";
    }
}

void shoroo_adi(int entekhab_mode) {
    srand(time(0));
    mode = entekhab_mode;
    talash = 0;
    bazi_tamam = false;

    if (mode == 1) {
        minNumber = 1;
        maxNumber = 100;
        jan = 7;
    } else {
        minNumber = 1;
        maxNumber = 1000;
        jan = 10;
    }

    number1 = rand() % (maxNumber - minNumber + 1) + minNumber;
    sakht_ghalb();
    payam_natije = "عددی بین " + to_string(minNumber) + " تا " + to_string(maxNumber) + " انتخاب شد. حدس بزن!";
}

void shoroo_sefareshi(int had_aghal, int had_aksar, int tedad_jan) {
    srand(time(0));
    mode = 3;
    talash = 0;
    bazi_tamam = false;

    minNumber = had_aghal;
    maxNumber = had_aksar;

    if (minNumber > maxNumber) {
        int temp = minNumber;
        minNumber = maxNumber;
        maxNumber = temp;
    }

    if (tedad_jan < 1) {
        jan = 1;
    } else {
        jan = tedad_jan;
    }

    number1 = rand() % (maxNumber - minNumber + 1) + minNumber;
    sakht_ghalb();
    payam_natije = "بازی سفارشی (" + to_string(minNumber) + " تا " + to_string(maxNumber) + ") شروع شد!";
}

void baresi_hads(int adad_karbar) {
    if (bazi_tamam == true) {
        return;
    }

    number2 = adad_karbar;

    if (number2 < minNumber || number2 > maxNumber) {
        payam_natije = "خطا! عدد باید بین " + to_string(minNumber) + " تا " + to_string(maxNumber) + " باشد.";
        return;
    }

    talash++;
    jan--;
    sakht_ghalb();

    if (number1 == number2) {
        bazi_tamam = true;
        payam_natije = "آفرین! درست حدس زدید! تعداد تلاش: " + to_string(talash);

        bool record_jadid = false;
        if (mode == 1 && record100 > talash) {
            record100 = talash;
            record_jadid = true;
        }
        else if (mode == 2 && record1000 > talash) {
            record1000 = talash;
            record_jadid = true;
        }

        if (record_jadid == true) {
            payam_natije += " (رکورد جدید!)";
            ofstream fileOut(masir_file);
            if (fileOut.is_open()) {
                fileOut << record100 << " " << record1000;
                fileOut.close();
            }
        }
        payam_record = "رکورد (1-100): " + to_string(record100) + " | رکورد (1-1000): " + to_string(record1000);
    }
    else if (jan == 0) {
        bazi_tamam = true;
        payam_natije = "باختید! جان تمام شد. عدد درست این بود: " + to_string(number1);
    }
    else {
        if (number1 > number2) {
            payam_natije = "اشتباه است، عدد من بزرگتر است";
        } else {
            payam_natije = "اشتباه است، عدد من کوچکتر است";
        }

        if (abs(number1 - number2) <= 5) {
            payam_natije += " (خیلی نزدیکی - داغ!)";
        }
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_hadsadad_MainActivity_tanzimMasirVaShoroo(JNIEnv* env, jobject, jstring path) {
    const char* cPath = env->GetStringUTFChars(path, nullptr);
    masir_file = string(cPath) + "/records.txt";
    env->ReleaseStringUTFChars(path, cPath);
    bar_gozari_record();
    shoroo_adi(1);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_hadsadad_MainActivity_shorooAdiJNI(JNIEnv*, jobject, jint m) {
    shoroo_adi(m);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_hadsadad_MainActivity_shorooSefareshiJNI(JNIEnv*, jobject, jint minV, jint maxV, jint janV) {
    shoroo_sefareshi(minV, maxV, janV);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_hadsadad_MainActivity_baresiHadsJNI(JNIEnv*, jobject, jint hads) {
    baresi_hads(hads);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_hadsadad_MainActivity_getNatije(JNIEnv* env, jobject) {
    return env->NewStringUTF(payam_natije.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_hadsadad_MainActivity_getGhalb(JNIEnv* env, jobject) {
    return env->NewStringUTF(payam_ghalb.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_hadsadad_MainActivity_getRecord(JNIEnv* env, jobject) {
    return env->NewStringUTF(payam_record.c_str());
}

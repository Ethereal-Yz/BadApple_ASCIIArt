#include <opencv2/opencv.hpp>
#include <iostream>
#include <Windows.h>

using namespace cv;
using namespace std;

const char* char_list = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
double len = 255.0 / (strlen(char_list)-1);

int main() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hConsoleOutput, &csbi);
    int console_cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int console_rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsoleOutput, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsoleOutput, &cursorInfo);

    VideoCapture cap("E:\\Coding\\CppProject\\CharPic\\BadAppleShadow.mp4");
    if (!cap.isOpened()) {
        cerr << "Error: Coule not open the file." << endl;
        return -1;
    }

    double video_ratio = cap.get(CAP_PROP_FRAME_WIDTH) / cap.get(CAP_PROP_FRAME_HEIGHT);
    double console_char_ratio = 2.0;

    Mat frame, frame_resize, frame_gray;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;
        int width = console_cols;
        int height = width / (video_ratio * console_char_ratio);
        if (height > console_rows) {
            height = console_rows;
            width = height * video_ratio * console_char_ratio;
        }

        resize(frame, frame_resize, Size(width, height));
        cvtColor(frame_resize, frame_gray, COLOR_BGR2GRAY);

        String txt = "";
        int theight = frame_gray.rows;
        int twidth = frame_gray.cols;
        for (int j = 0; j < theight; j++) {
            uchar* row_ptr = frame_gray.ptr<uchar>(j);
            for (int i = 0; i < twidth; i++) {
                int p = row_ptr[i];
                int char_idx = p / len;
                txt += char_list[char_idx];
            }
            txt += "\n";
        }

        COORD pos = {0, 0};
        SetConsoleCursorPosition(hConsoleOutput, pos);
        cout << txt;
        Sleep(33.33);
    }
    return 0;
}
#include <cstdio>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

// Linux에서 비동기 키 입력 체크를 위한 간단한 함수
bool kbhit() {
  struct termios oldt, newt;
  int ch;
  int oldf;

  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
  fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

  ch = getchar();

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  fcntl(STDIN_FILENO, F_SETFL, oldf);

  if (ch != EOF) {
    ungetc(ch, stdin);
    return true;
  }

  return false;
}

bool GetAsyncKeyState(int key) {
  if (kbhit()) {
    int ch = getchar();
    return (ch == key || ch == (key - 32)); // 대소문자 모두 체크
  }
  return false;
}

#include <System.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <future>
#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/videoio.hpp>
#include <string>
#include <thread>

using namespace std;

// 사용자로부터 맵 파일 이름을 입력받는 함수 : 저장되는 맵 파일 이름에 이용됨
inline void UserInputMapFileName(string &mapFileName);

// Processing function that runs in background thread
int processing(ORB_SLAM2::System *pSLAM);

int main(void) {
  string userInputMapFileName;
  UserInputMapFileName(userInputMapFileName);

  // Check if map directory exists
  if (![]() {
        boost::filesystem::path mapDir("../data/map/");
        if (boost::filesystem::create_directory(mapDir))
          cout << "Map directory not found. Create a directory."
               << " (ORB-SLAM/data/map/)" << endl;
        else
          cout << "Map directory checking OK." << " (ORB-SLAM/data/map/)"
               << endl;
        return boost::filesystem::exists(mapDir) ? true : false;
      }()) {
    cerr << "Directory not found. No directory created." << endl;
    return 1;
  }

  const bool mapSave = true, reuseMap = false;
  const string VOCABULARY_PATH = "../data/vocabulary/";
  const string FILE_NAME = "ORBvoc.bin";

  ifstream txtVocaFileCheck;
  txtVocaFileCheck.open(VOCABULARY_PATH + FILE_NAME);
  if (txtVocaFileCheck.eof() || !txtVocaFileCheck.is_open()) {
    cerr << "\n" << VOCABULARY_PATH + FILE_NAME << " : File not found.\n";
    cout << "Press any key to exit..." << endl;
    return 0;
  }
  txtVocaFileCheck.close();

  // Create SLAM system with viewer enabled
  const bool useViewer = true; // Now works on macOS!
  ORB_SLAM2::System SLAM(VOCABULARY_PATH + FILE_NAME,
                         "../data/parameter/Monocular/TUM2.yaml",
                         ORB_SLAM2::System::MONOCULAR, useViewer, mapSave, reuseMap,
                         userInputMapFileName);

  // Run processing in async thread
  auto resultFuture = async(launch::async, processing, &SLAM);

  // Run viewer on main thread (required for macOS)
  SLAM.RunViewer();

  return resultFuture.get();
}

int processing(ORB_SLAM2::System *pSLAM) {
  cout << endl << "-------" << endl;
  cout << "Start processing video sequences ..." << endl;
  cout << "Key-stroke \'q\' : End program loop." << endl;

  cv::VideoCapture capture(1); // default camera open
  capture.set(cv::CAP_PROP_FRAME_WIDTH, 640);
  capture.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

  cv::Mat video;
  vector<double> vTimestamps;
  chrono::system_clock::time_point startTime, endTime;
  startTime = chrono::system_clock::now();

  while (true) {
    capture >> video;
    endTime = chrono::system_clock::now();
    double timestamp = chrono::duration<double>(endTime - startTime).count();
    cv::Mat Tcw = pSLAM->TrackMonocular(video, timestamp);
    std::cout << Tcw << std::endl;
    vTimestamps.push_back(timestamp);
    if (GetAsyncKeyState('q') || GetAsyncKeyState('Q'))
      break; // 'q' Key 입력시 반복문을 빠져나온다.
  }

  pSLAM->Shutdown();
  capture.release();

  sort(vTimestamps.begin(), vTimestamps.end());

  double totalTime = 0.;
  size_t nSize = vTimestamps.size();
  for (double elem : vTimestamps)
    totalTime += elem;
  cout << "-------" << endl << endl;
  cout << "median tracking time: " << vTimestamps[nSize / 2] << endl;
  cout << "mean tracking time: " << totalTime / nSize << endl;

  // Save camera trajectory
  pSLAM->SaveKeyFrameTrajectoryTUM("KeyFrameTrajectory.txt");

  return 0;
}

void UserInputMapFileName(string &mapFileName) {
  cout << "Enter the name of the map file to be saved : ";
  getline(cin, mapFileName);
}

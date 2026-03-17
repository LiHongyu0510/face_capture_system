#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main()
{
    VideoCapture cap(0);

    if (!cap.isOpened())
    {
        cout << "Camera open failed!" << endl;
        return -1;
    }

    CascadeClassifier faceCascade;

    if (!faceCascade.load("../haarcascade_frontalface_default.xml"))
    {
        cout << "Load cascade failed!" << endl;
        return -1;
    }

    int capture_count = 0;

    Mat frame, gray;

    while (true)
    {
        cap >> frame;

        if (frame.empty())
            break;

        cvtColor(frame, gray, COLOR_BGR2GRAY);

        vector<Rect> faces;

        faceCascade.detectMultiScale(
                gray,
                faces,
                1.3,
                5,
                0,
                Size(30,30)
        );

        for (size_t i = 0; i < faces.size(); i++)
        {
            Rect face = faces[i];

            rectangle(frame, face, Scalar(255,0,0),2);

            Mat face_img = frame(face);

            string filename = "../captures/face_" + to_string(capture_count) + ".jpg";

            imwrite(filename, face_img);

            capture_count++;

            putText(frame,
                    "Captured",
                    Point(face.x, face.y - 10),
                    FONT_HERSHEY_SIMPLEX,
                    0.6,
                    Scalar(0,255,0),
                    2);
        }

        imshow("Face Capture System", frame);

        char key = waitKey(30);

        if (key == 27)
            break;
    }

    cap.release();
    destroyAllWindows();

    cout << "Total captured: " << capture_count << endl;

    return 0;
}

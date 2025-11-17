#include <opencv2/opencv.hpp>
#include <iostream>
#include <map>

using namespace cv;
using namespace std;

// Person tracking structure
struct Person {
    int id;
    Point centroid;
    Point last_centroid;
    bool counted_in = false;
    bool counted_out = false;
};

// Euclidean distance function
double euclideanDistance(const Point& p1, const Point& p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int main(int argc, char** argv) {

    if (argc < 2) {
        cout << "Usage: ./people_counter <path_to_video>" << endl;
        return -1;
    }

    string videoPath = argv[1];
    VideoCapture cap(videoPath);

    if (!cap.isOpened()) {
        cout << "Error: Cannot open video file: " << videoPath << endl;
        return -1;
    }

    cout << "Video loaded successfully: " << videoPath << endl;

    // HOG detector for people
    HOGDescriptor hog;
    hog.setSVMDetector(HOGDescriptor::getDefaultPeopleDetector());

    int inCount = 0, outCount = 0;
    map<int, Person> tracked_people;
    int next_person_id = 0;

    Mat frame;
    int frame_width = 640;
    int frame_height = 480;
    int lineY = frame_height / 2; // middle of frame

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // Resize frame
        resize(frame, frame, Size(frame_width, frame_height));

        vector<Rect> detections;
        hog.detectMultiScale(frame, detections);

        // Track persons
        for (const Rect& box : detections) {
            Point new_centroid(box.x + box.width / 2, box.y + box.height / 2);
            double min_dist = 1e9;
            int best_match = -1;

            for (auto& [id, p] : tracked_people) {
                double dist = euclideanDistance(p.centroid, new_centroid);
                if (dist < min_dist) {
                    min_dist = dist;
                    best_match = id;
                }
            }

            if (best_match != -1 && min_dist < 50) {
                tracked_people[best_match].last_centroid = tracked_people[best_match].centroid;
                tracked_people[best_match].centroid = new_centroid;
            } else {
                Person p;
                p.id = next_person_id++;
                p.centroid = new_centroid;
                p.last_centroid = new_centroid;
                tracked_people[p.id] = p;
            }
        }

        // Draw count line
        line(frame, Point(0, lineY), Point(frame.cols, lineY), Scalar(0, 0, 255), 3);

        // Count people crossing the line
        for (auto& [id, p] : tracked_people) {
            rectangle(frame, Rect(p.centroid.x - 20, p.centroid.y - 40, 40, 80), Scalar(0, 255, 0), 2);
            circle(frame, p.centroid, 5, Scalar(255, 0, 0), -1);
            putText(frame, "ID:" + to_string(id), p.centroid, FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);

            if (!p.counted_in && p.last_centroid.y < lineY && p.centroid.y >= lineY) {
                inCount++;
                p.counted_in = true;
            }
            if (!p.counted_out && p.last_centroid.y > lineY && p.centroid.y <= lineY) {
                outCount++;
                p.counted_out = true;
            }
        }

        putText(frame, "IN: " + to_string(inCount), Point(20, 40), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 3);
        putText(frame, "OUT: " + to_string(outCount), Point(20, 80), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 0, 255), 3);

        imshow("People Counter", frame);
        if (waitKey(1) == 27) break; // ESC to exit
    }

    cout << "Final IN: " << inCount << "  OUT: " << outCount << endl;

    return 0;
}


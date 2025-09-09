#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;

Mat computeenergy(Mat &img)
{
    Mat energy(img.rows, img.cols, CV_64F); // assigning deafualt values as 64 bit float values
    for (int i = 0; i < img.rows; i++)
    {
        for (int j = 0; j < img.cols; j++)
        {
            Vec3b pixel1 = (i == 0) ? Vec3b(255, 255, 255) : img.at<Vec3b>(i - 1, j);
            Vec3b pixel2 = (i == img.rows - 1) ? Vec3b(255, 255, 255) : img.at<Vec3b>(i + 1, j);
            Vec3b pixel3 = (j == 0) ? Vec3b(255, 255, 255) : img.at<Vec3b>(i, j - 1);
            Vec3b pixel4 = (j == img.cols - 1) ? Vec3b(255, 255, 255) : img.at<Vec3b>(i, j + 1);
            long long sum1 = 0, sum2 = 0;
            for (int k = 0; k < 3; k++)
            {
                sum1 += pow((pixel1[k] - pixel2[k]), 2);
                sum2 += pow((pixel3[k] - pixel4[k]), 2);
            }
            energy.at<double>(i, j) = sqrt(sum1 + sum2);//finding energy vakues of each pixel by doing sqrt((up-down)^2+(left-right)^2
        }
    }
    return energy;
}

void verticalseamremoval(Mat &img, string s)
{
    Mat energy = computeenergy(img);
    // DP for cumulative energy
    for (int i = 1; i < img.rows; i++)
    {
        for (int j = 0; j < img.cols; j++)
        {
            double x1 = (j == 0) ? DBL_MAX : energy.at<double>(i - 1, j - 1);
            double x2 = energy.at<double>(i - 1, j);
            double x3 = (j == img.cols - 1) ? DBL_MAX : energy.at<double>(i - 1, j + 1);
            double x = min(x1, min(x2, x3));//checking up left,up,up right for max value and summing up
            energy.at<double>(i, j) += x;
        }
    }

    // Find minimum energy in last row
    int *arr = new int[img.rows];
    double min1 = energy.at<double>(img.rows - 1, 0);
    int index = 0;
    for (int i = 1; i < img.cols; i++)
    {
        if (min1 > energy.at<double>(img.rows - 1, i))
        {
            min1 = energy.at<double>(img.rows - 1, i);
            index = i;
        }
    }
    arr[img.rows - 1] = index;//adding the last row minimum for seam removal

    // Backtracking
    for (int i = img.rows - 2; i >= 0; i--)
    {
        double a = energy.at<double>(i, index);
        double b = (index > 0) ? energy.at<double>(i, index - 1) : DBL_MAX;
        double c = (index < img.cols - 1) ? energy.at<double>(i, index + 1) : DBL_MAX;
        if (b <= a && b <= c)
            index = index - 1;
        else if (c <= a && c <= b)
            index = index + 1;
        arr[i] = index;
    }
    // draw seam
    Mat vis(img.rows, img.cols - 1, img.type());
    vis = img.clone();
    for (int i = 0; i < img.rows; i++)
    {
        vis.at<Vec3b>(i, arr[i]) = Vec3b(0, 0, 255); // red
    }

    if (s == "vertical")
    {
        imshow("image", vis);
        waitKey(2);
    }
    else
    {
        transpose(vis, vis);
        imshow("image", vis);
        waitKey(2);
    }

    // Remove seam
    Mat img1(img.rows, img.cols - 1, img.type());
    for (int i = 0; i < img.rows; i++)
    {
        int y = 0;
        for (int j = 0; j < img.cols; j++)
        {
            if (j == arr[i])
                continue;
            img1.at<Vec3b>(i, y) = img.at<Vec3b>(i, j);
            y++;
        }
    }
    img = img1;

    delete[] arr;
}

int main()
{
    cout << "Provide image for seam carving: ";
    string s;
    cin >> s;
    Mat img = imread(s);
    if (img.empty())
    {
        cout << "Please provide correct path\n";
        return 0;
    }

    int newwidth, newheight;
    cout << "Dimensions of image are: " << img.cols << " x " << img.rows << "\n";
    cout << "Provide new width and height: ";
    cin >> newwidth >> newheight;
    if ((newwidth >= img.cols && newheight >= img.rows) || (newwidth == 0 && newheight == 0))
    {
        cout << "Give valid dimensions";
        return 0;
    }
    newwidth = (newwidth <= img.cols) ? newwidth : img.cols;    // if new width greater than the originalwidth setting width to image width
    newheight = (newheight <= img.rows) ? newheight : img.rows; // if new height greater than the original height setting heigth to image height

    int orgcols = img.cols;
    int orgrows = img.rows;
    while (orgcols != newwidth)
    {
        verticalseamremoval(img, "vertical");
        // imshow("images",img);
        // waitKey(2);
        orgcols--;
    }
    while (orgrows != newheight)
    {
        transpose(img, img); // such that can you use same logic as vertical seam
        verticalseamremoval(img, "horizontal");
        transpose(img, img);
        // imshow("images",img);
        // waitKey(2);
        orgrows--;
    }

    imshow("Final Image", img);
    waitKey(0);
    return 0;
}

Mat blur_img = img.clone();
GaussianBlur(blur_img, blur_img, cv::Size(5, 5), 0, 0);
imshow("Blurred Image", blur_img);
waitKey(0);
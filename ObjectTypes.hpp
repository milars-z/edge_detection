#ifndef OBJECT_TYPES_HPP
#define OBJECT_TYPES_HPP

#include <opencv2/opencv.hpp>
#include <vector>

struct DetectedObject {
    int id;                     // 临时分配的ID 
    cv::Rect box;               // 原始图像上的包围盒
    std::vector<float> feature; // 提取出的特征向量 (用于匹配身份)
    float score;                // 检测置信度/热力值
    std::string match_name;     // 匹配到的名称 (默认为空)
    float match_dist;           // 匹配距离 (越小越相似)
};

#endif // OBJECT_TYPES_HPP
#include "AttentionDetector.hpp"
#include "FeatureManager.hpp"
#include "CameraEngine.hpp" 
#include <iostream>
#include <mutex>
#include <cstdlib>

using namespace std;
using namespace cv;

mutex frame_mtx;
Mat shared_frame;

int main() {
    string model_path = "model/mobilenet_v2_slice.onnx";
    
    //线程设置
    cv::setNumThreads(1);

    setenv("OMP_NUM_THREADS", "1", 1);
    setenv("OPENBLAS_NUM_THREADS", "1", 1);
    setenv("MKL_NUM_THREADS", "1", 1);

    // 图像检测模块模块
    AttentionDetector detector(model_path);
    // 特征管理模块
    FeatureManager feat_mgr("my_features.yml"); 
    // Camera硬件层
    CameraEngine cam;

    //开启线程，将当前帧保存至shared_frame
    cam.onFrame([&](const Mat& img){
        if(img.empty()) return;
        lock_guard<mutex> lock(frame_mtx);
        img.copyTo(shared_frame);
    });

    // 启动camera线程开始接受数据
    cam.start(); 

    namedWindow("Demo", WINDOW_AUTOSIZE);
    Mat current_frame, display_frame;

    while(true) {
        {
            //检测shared_frame是否有图片，如果有则处理img数据
            lock_guard<mutex> lock(frame_mtx);
            if(shared_frame.empty()) {
                waitKey(10); continue;
            }
            shared_frame.copyTo(current_frame);
        }

        // 保存原始帧
        display_frame = current_frame.clone();

        // 获取检测结果
        // DetectedObject类别的向量，用来保存所有检测到的obj
        vector<DetectedObject> objects = detector.detect(current_frame);

        // 绘制普通检测框
        // 仅用于但模块时演示或debug，实际运行不需要
        for(auto& obj : objects) {
            rectangle(display_frame, obj.box, Scalar(0, 255, 0), 2);
            // 显示 ID
            putText(display_frame, to_string(obj.id), Point(obj.box.x, obj.box.y-5), 
                    FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0,255,0), 1);
        }

        imshow("Demo", display_frame);

        // 单模块按键演示
        int key = waitKey(30);
        if (key == 'q') break;
        

        // [B] 更新背景
        if (key == 'b') {
            detector.update_background(current_frame);
        }
        
        // [S] 保存最大的物体为 "obj_1"
        else if (key == 's') {
            if (objects.empty()) {
                cout << "画面中没有物体，无法保存。" << endl;
            } else {
                // 找面积最大的物体
                int max_idx = 0; 
                float max_area = 0;
                for(int i=0; i<objects.size(); i++) {
                    if (objects[i].score > max_area) {
                        max_area = objects[i].score;
                        max_idx = i;
                    }
                }
                feat_mgr.save_feature(objects[max_idx], "obj_1");
            }
        }

        // [M] 匹配 "obj_1"
        else if (key == 'm') {
            // 调用匹配函数，它会修改 objects 里的 match_name
            // 在主函数中调用，用来检测不同的物品
            // 返回该物体的id，后续需要传入该id的属性，例如中心点坐标给机械臂抓取，方位机械臂移动到该方位
            int idx = feat_mgr.match_object("obj_1", objects, 0.4f); // 阈值 0.4
            
            if (idx != -1) {
                // 高亮显示匹配到的物体
                // 演示用
                // 检测到后将信息返回给主线程核心或者机械臂核心处理
                Rect b = objects[idx].box;
                rectangle(display_frame, b, Scalar(0, 0, 255), 3); // 红色框
                putText(display_frame, "Found: obj_1", Point(b.x, b.y+b.height+20), 
                        FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0,0,255), 2);
                
                imshow("Demo", display_frame); 
                cout << ">>> 匹配成功，按任意键继续..." << endl;
                waitKey(0);
            } else {
                cout << ">>> 未找到 obj_1" << endl;
            }
        }
    }
    
    return 0;
}
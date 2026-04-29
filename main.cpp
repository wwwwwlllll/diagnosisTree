/**
 * @file main.cpp
 * @brief FTA树编辑器主程序入口
 * 
 * 该文件是diagnosisTree项目的主程序入口，负责：
 * - 初始化Qt应用程序
 * - 创建主窗口
 * - 启动应用程序事件循环
 * 
 * diagnosisTree是一个基于Qt5.14的图形化FTA（故障树分析）编辑器，
 * 用于现代装备设备的故障树建造和分析。
 */

#include "widget.h"

#include <QApplication>

/**
 * @brief 主函数
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 应用程序退出码
 */
int main(int argc, char *argv[])
{
    // 创建Qt应用程序实例
    QApplication a(argc, argv);
    
    // 设置应用程序名称
    a.setApplicationName(QObject::tr("FTA Diagnosis Tree"));
    a.setApplicationVersion(QObject::tr("1.0"));
    a.setOrganizationName(QObject::tr("Diagnosis Tree"));
    
    // 创建主窗口
    Widget w;
    
    // 显示主窗口
    w.show();
    
    // 进入应用程序事件循环
    return a.exec();
}
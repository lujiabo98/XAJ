# XAJ
把XinanjiangModel仓库的程序改成COM组件（.dll）

# 2021/8/16
完成改写，具体操作过程见[【C++】07 新安江模型COM组件](https://blog.csdn.net/weixin_43012724/article/details/119712548)

## 使用小时尺度的 COM 组件

此分支的源码支持以小时为单位指定时段长。仓库根目录随附的 `XAJ.dll` 和 `XAJ.tlb` 是历史版本。使用小时修复时，请从当前源码重新编译组件。

1. 在 Windows 安装带有 C++ 桌面开发、ATL 和 Windows SDK 的 Visual Studio。打开 `XAJ.vcxproj`，选择 `Release | x64`。使用 Visual Studio 2022 时，可将平台工具集设为 v143。在采用免注册 COM 部署时，将项目的“链接器 → 常规 → 注册输出”设为“否”。
2. 编译后让 x64 客户端加载**生成目录中的新 DLL**。原有 `IModel::Run` 和 CLSID 均可继续使用。采用免注册 COM 时，在客户端的应用程序清单中声明同目录的 `XAJ.dll`、模型 CLSID `{e002b0ec-9a5c-44c8-8b96-bb7648d05f25}` 和线程模型 `Apartment`。采用已注册部署时，将组件注册指向新生成的 DLL。示例客户端在编译时也要能通过 `#import "XAJ.dll"` 找到组件。
3. 把 `P.txt`、`EM.txt`、`watershed.txt`、`parameter.txt`、`time.txt` 放到传给 `Run` 的可执行文件路径所在目录。逐小时计算将 `time.txt` 写为 `1`，逐日计算写为 `24`。降雨和水面蒸发均填写该时段累计水深（mm），雨、蒸发行数应一致，站点顺序应与流域文件对应。消退和自由水出流参数按原日基准输入，马斯京根传播时间 `KE` 以 h 计。运行成功后，`Q.txt` 的每一行对应一个时段，单位为 m³/s。

小时模型按该时段长度把径流深折算为流量。面积达到 200 km² 的单元使用本单元上一时段的河网流量。河道分段同时检查总传播时间、权重和演算系数。遇到无可行分段的参数，或无效的时段长时，`Run` 返回失败的 `HRESULT`。客户端应先检查该返回值，失败时立即在同一线程调用 `GetErrorInfo` 读取错误说明，避免把目录中已有的 `Q.txt` 作为本次结果。

# 作者简介
您好，很高兴认识您！ 我叫卢家波，河海大学水文学及水资源博士研究生，研究兴趣为高效洪水淹没预测、洪水灾害预警、机器学习、替代模型和降阶模型。 变化环境下，极端洪水事件多发，我希望能通过研究为水灾害防御做出贡献，为人民服务。 我很乐意与您交流和研究合作，交流请添加我的微信 Jiabo_Lu。 个人主页 [https://lujiabo98.github.io](https://lujiabo98.github.io) 个人简历 [https://lujiabo98.github.io/file/CV_JiaboLu_zh.pdf](https://lujiabo98.github.io/file/CV_JiaboLu_zh.pdf) CSDN博客 [https://blog.csdn.net/weixin_43012724?type=blog](https://blog.csdn.net/weixin_43012724?type=blog)

# HoldDownClicker

<p align="center">
  <img src="./Resources/Icon.ico">
</p>
<h3 align="center">HoldDownClicker</h3>
<h4 align="center">
  按住滑鼠側鍵來連點滑鼠左鍵的 Windows 小工具。
</h4>

## 功能

- 按住滑鼠側鍵 `XButton2` 會連續點擊滑鼠左鍵（可開啟／關閉）
- 預設連點間隔為 `1ms`

## 使用方式

1. 開啟程式
2. 在「間隔(毫秒)」輸入框中設定連點間隔
3. 按下「啟動」
4. 按住滑鼠側鍵 `XButton2`
5. 程式會持續送出滑鼠左鍵點擊
6. 放開 `XButton2` 後停止連點
7. 按下「停用」可關閉功能

## 按鍵說明

| 操作            | 功能                   |
| --------------- | ---------------------- |
| 啟動 / 停用按鈕 | 切換連點功能           |
| XButton2        | 按住時觸發滑鼠左鍵連點 |
| 間隔(毫秒)      | 設定連點間隔           |

## 建置需求

- C++23
- CMake 3.30 或以上
- MSVC / Visual Studio Build Tools
- Windows SDK

## 建置方式

```bash
cmake -S . -B build
cmake --build build
```

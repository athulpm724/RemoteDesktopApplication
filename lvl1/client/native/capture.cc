#include <napi.h>
#include <windows.h>
#include <vector>

Napi::Value CaptureScreen(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();

    int width  = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);

    HDC hScreen = GetDC(NULL);
    HDC hDC     = CreateCompatibleDC(hScreen);
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreen, width, height);
    SelectObject(hDC, hBitmap);

    BitBlt(hDC, 0, 0, width, height, hScreen, 0, 0, SRCCOPY);

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;   // top-down bitmap
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    // ✅ BUFFER IS DECLARED HERE
    std::vector<uint8_t> buffer(width * height * 4);

    GetDIBits(
        hDC,
        hBitmap,
        0,
        height,
        buffer.data(),
        &bmi,
        DIB_RGB_COLORS
    );

    DeleteObject(hBitmap);
    DeleteDC(hDC);
    ReleaseDC(NULL, hScreen);

    // ✅ CORRECT Copy() USAGE
    return Napi::Buffer<uint8_t>::Copy(
        env,
        buffer.data(),
        buffer.size()
    );
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set("capture", Napi::Function::New(env, CaptureScreen));
    return exports;
}

NODE_API_MODULE(capture, Init)


/*
    CImage_Save.cpp
    2026-11-30

    CImage::Save() による PNG / BMP 保存テスト
*/

#pragma warning(disable:4996)

#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <atlimage.h>

#pragma comment(lib, "gdiplus.lib")

int _tmain()
{
    TCHAR temp_path[MAX_PATH] = { 0 };
    TCHAR save_dir[MAX_PATH] = { 0 };
    TCHAR png_path[MAX_PATH] = { 0 };
    TCHAR bmp_path[MAX_PATH] = { 0 };

    DWORD len = ::GetTempPath(MAX_PATH, temp_path);
    if (len == 0 || len >= MAX_PATH) {
        _tprintf(_T("GetTempPath failed\n"));
        return 1;
    }

    _stprintf(save_dir, _T("%sCImage_SaveTest"), temp_path);

    if (!::CreateDirectory(save_dir, NULL) &&
        ::GetLastError() != ERROR_ALREADY_EXISTS) {
        _tprintf(_T("CreateDirectory failed\n"));
        return 1;
    }

    _stprintf(png_path, _T("%s\\test.png"), save_dir);
    _stprintf(bmp_path, _T("%s\\test.bmp"), save_dir);

    // 32bit画像（Alpha付き）
    CImage image;

    if (!image.Create(256, 128, 32, CImage::createAlphaChannel)) {
        _tprintf(_T("CImage::Create failed\n"));
        return 1;
    }

    // BGRA 形式で画像データを設定
    for (int y = 0; y < image.GetHeight(); y++) {
        for (int x = 0; x < image.GetWidth(); x++) {

            BYTE alpha = 255;

            if (x < 85) {
                alpha = 0;
            }
            else if (x < 170) {
                alpha = 128;
            }

            // Premultiplied Alpha
            BYTE r = (BYTE)(200 * alpha / 255);
            BYTE g = (BYTE)(100 * alpha / 255);
            BYTE b = (BYTE)( 50 * alpha / 255);

            BYTE* pixel = (BYTE*)image.GetPixelAddress(x, y);

            pixel[0] = b;
            pixel[1] = g;
            pixel[2] = r;
            pixel[3] = alpha;
        }
    }

    // PNG 保存
    HRESULT hr = image.Save(png_path);

    _tprintf(_T("PNG : %s\n"), png_path);
    _tprintf(_T("      HRESULT = 0x%08lX\n"), (DWORD)hr);

    // BMP 保存
    hr = image.Save(bmp_path);

    _tprintf(_T("BMP : %s\n"), bmp_path);
    _tprintf(_T("      HRESULT = 0x%08lX\n"), (DWORD)hr);

    image.Destroy();

    return 0;
}


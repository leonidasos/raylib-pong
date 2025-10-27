//
// Created by leoni on 22.10.2025.
//

#ifndef THE_GAMING_WINDOW_H
#define THE_GAMING_WINDOW_H
#include <memory>

namespace Core
{
    class Window
    {
    public:
        Window();

        ~Window();

        void GameToggleFullScreenWindow(int width, int height);

        int GetWidth() const
        {
            return m_windowWidth;
        }

        int GetHeight() const
        {
            return m_windowWidth;
        }

        void SetWindowSize(const int width, const int height)
        {
            m_windowWidth = width;
            m_winHeight = height;
        }

        void SetFullScreenMode(const bool fullscreen)
        {
            m_fullScreenMode = fullscreen;
        }

        bool GetGameFullScreenMode() const
        {
            return m_fullScreenMode;
        }

        void CheckFullScreenMode();

        void Init();

        void UpdateScaleFactor(int initScreenWidth, int initScreenHeight, float &scaleFactor);

        int m_windowWidth;
        int m_winHeight;
        bool m_fullScreenMode;
    };
}


#endif //THE_GAMING_WINDOW_H

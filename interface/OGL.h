#ifndef OGL_H
#define OGL_H

#if defined(__OGL_USE_WIN32) // used detecting through CMake because its more reliable i think.
    #include <windows.h>
    static inline void *oglGetProcAddress(const char *name) { return wglGetProcAddress(name); }
#elif defined(__OGL_USE_EGL)
    #include <EGL/egl.h>
    static inline void *oglGetProcAddress(const char *name) { return eglGetProcAddress(name); }
#elif defined(__OGL_USE_GLX)
    #include <GL/glx.h>
    static inline void *oglGetProcAddress(const char *name)
    {
        #if defined(GLX_VERSION_1_4)
            return glXGetProcAddress(name);
        #elif defined(GLX_ARB_get_proc_address)
            return glXGetProcAddressARB(name);
        #else
            #error OpenGL GLX backend doesnt support dynamic loading of functions.
        #endif
    }
#else
    #error OpenGL backend doesnt specified/selected.
#endif

#endif
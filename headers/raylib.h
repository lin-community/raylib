// Raylib 5.x core C API header subset for Lin bindgen dogfooding.
// Defines C ABI structs, enums, flags, and core window/input/2D/3D/texture/font/audio functions.

#ifndef RAYLIB_H
#define RAYLIB_H

#include <stdbool.h>

#ifndef RLAPI
    #define RLAPI
#endif

#define RAYLIB_VERSION_MAJOR 5
#define RAYLIB_VERSION_MINOR 5
#define RAYLIB_VERSION_PATCH 0

#if defined(__cplusplus)
extern "C" {
#endif

//----------------------------------------------------------------------------------
// Structures Definition
//----------------------------------------------------------------------------------

// Vector2, 2 components
typedef struct Vector2 {
    float x;
    float y;
} Vector2;

// Vector3, 3 components
typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

// Vector4, 4 components
typedef struct Vector4 {
    float x;
    float y;
    float z;
    float w;
} Vector4;

// Quaternion, 4 components (Vector4 alias)
typedef Vector4 Quaternion;

// Matrix, 4x4 components, column major, OpenGL style, right-handed
typedef struct Matrix {
    float m0, m4, m8, m12;
    float m1, m5, m9, m13;
    float m2, m6, m10, m14;
    float m3, m7, m11, m15;
} Matrix;

// Color, 4 components, R8G8B8A8 (32bit)
typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Color;

// Rectangle, 4 components
typedef struct Rectangle {
    float x;
    float y;
    float width;
    float height;
} Rectangle;

// Image, pixel data stored in CPU memory (RAM)
typedef struct Image {
    void *data;
    int width;
    int height;
    int mipmaps;
    int format;
} Image;

// Texture, tex data stored in GPU memory (VRAM)
typedef struct Texture {
    unsigned int id;
    int width;
    int height;
    int mipmaps;
    int format;
} Texture;

// Texture2D, same as Texture
typedef Texture Texture2D;

// TextureCubemap, same as Texture
typedef Texture TextureCubemap;

// RenderTexture, fbo for texture rendering
typedef struct RenderTexture {
    unsigned int id;
    Texture texture;
    Texture depth;
} RenderTexture;

// RenderTexture2D, same as RenderTexture
typedef RenderTexture RenderTexture2D;

// GlyphInfo, font characters glyphs info
typedef struct GlyphInfo {
    int value;
    int offsetX;
    int offsetY;
    int advanceX;
    Image image;
} GlyphInfo;

// Font, font texture and GlyphInfo array data
typedef struct Font {
    int baseSize;
    int glyphCount;
    int glyphPadding;
    Texture2D texture;
    Rectangle *recs;
    GlyphInfo *glyphs;
} Font;

// Camera, defines position/orientation in 3d space
typedef struct Camera3D {
    Vector3 position;
    Vector3 target;
    Vector3 up;
    float fovy;
    int projection;
} Camera3D;

// Camera type fallback, defaults to Camera3D
typedef Camera3D Camera;

// Camera2D, defines position/orientation in 2d space
typedef struct Camera2D {
    Vector2 offset;
    Vector2 target;
    float rotation;
    float zoom;
} Camera2D;

// Wave, audio wave data
typedef struct Wave {
    unsigned int frameCount;
    unsigned int sampleRate;
    unsigned int sampleSize;
    unsigned int channels;
    void *data;
} Wave;

// Opaque structs declaration for AudioStream
typedef struct rAudioBuffer rAudioBuffer;
typedef struct rAudioProcessor rAudioProcessor;

// AudioStream, custom audio stream
typedef struct AudioStream {
    rAudioBuffer *buffer;
    rAudioProcessor *processor;
    unsigned int sampleRate;
    unsigned int sampleSize;
    unsigned int channels;
} AudioStream;

// Sound
typedef struct Sound {
    AudioStream stream;
    unsigned int frameCount;
} Sound;

// Music, audio stream, anything longer than ~10 seconds should be streamed
typedef struct Music {
    AudioStream stream;
    unsigned int frameCount;
    bool looping;
    int ctxType;
    void *ctxData;
} Music;

//----------------------------------------------------------------------------------
// Enumerators Definition
//----------------------------------------------------------------------------------

// System/Window config flags
typedef enum {
    FLAG_VSYNC_HINT                = 0x00000040,
    FLAG_FULLSCREEN_MODE           = 0x00000002,
    FLAG_WINDOW_RESIZABLE          = 0x00000004,
    FLAG_WINDOW_UNDECORATED        = 0x00000008,
    FLAG_WINDOW_HIDDEN             = 0x00000080,
    FLAG_WINDOW_MINIMIZED          = 0x00000200,
    FLAG_WINDOW_MAXIMIZED          = 0x00000400,
    FLAG_WINDOW_UNFOCUSED          = 0x00000800,
    FLAG_WINDOW_TOPMOST            = 0x00001000,
    FLAG_WINDOW_ALWAYS_RUN         = 0x00000100,
    FLAG_WINDOW_TRANSPARENT        = 0x00000010,
    FLAG_WINDOW_HIGHDPI            = 0x00002000,
    FLAG_WINDOW_MOUSE_PASSTHROUGH  = 0x00004000,
    FLAG_BORDERLESS_WINDOWED_MODE  = 0x00008000,
    FLAG_MSAA_4X_HINT              = 0x00000020,
    FLAG_INTERLACED_HINT           = 0x00010000
} ConfigFlags;

// Trace log level
typedef enum {
    LOG_ALL = 0,
    LOG_TRACE,
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_FATAL,
    LOG_NONE
} TraceLogLevel;

// Keyboard keys (US keyboard layout)
typedef enum {
    KEY_NULL            = 0,
    KEY_APOSTROPHE      = 39,
    KEY_COMMA           = 44,
    KEY_MINUS           = 45,
    KEY_PERIOD          = 46,
    KEY_SLASH           = 47,
    KEY_ZERO            = 48,
    KEY_ONE             = 49,
    KEY_TWO             = 50,
    KEY_THREE           = 51,
    KEY_FOUR            = 52,
    KEY_FIVE            = 53,
    KEY_SIX             = 54,
    KEY_SEVEN           = 55,
    KEY_EIGHT           = 56,
    KEY_NINE            = 57,
    KEY_SEMICOLON       = 59,
    KEY_EQUAL           = 61,
    KEY_A               = 65,
    KEY_B               = 66,
    KEY_C               = 67,
    KEY_D               = 68,
    KEY_E               = 69,
    KEY_F               = 70,
    KEY_G               = 71,
    KEY_H               = 72,
    KEY_I               = 73,
    KEY_J               = 74,
    KEY_K               = 75,
    KEY_L               = 76,
    KEY_M               = 77,
    KEY_N               = 78,
    KEY_O               = 79,
    KEY_P               = 80,
    KEY_Q               = 81,
    KEY_R               = 82,
    KEY_S               = 83,
    KEY_T               = 84,
    KEY_U               = 85,
    KEY_V               = 86,
    KEY_W               = 87,
    KEY_X               = 88,
    KEY_Y               = 89,
    KEY_Z               = 90,
    KEY_LEFT_BRACKET    = 91,
    KEY_BACKSLASH       = 92,
    KEY_RIGHT_BRACKET   = 93,
    KEY_GRAVE           = 96,
    KEY_SPACE           = 32,
    KEY_ESCAPE          = 256,
    KEY_ENTER           = 257,
    KEY_TAB             = 258,
    KEY_BACKSPACE       = 259,
    KEY_INSERT          = 260,
    KEY_DELETE          = 261,
    KEY_RIGHT           = 262,
    KEY_LEFT            = 263,
    KEY_DOWN            = 264,
    KEY_UP              = 265,
    KEY_PAGE_UP         = 266,
    KEY_PAGE_DOWN       = 267,
    KEY_HOME            = 268,
    KEY_END             = 269,
    KEY_F1              = 290,
    KEY_F2              = 291,
    KEY_F3              = 292,
    KEY_F4              = 293,
    KEY_F5              = 294,
    KEY_F6              = 295,
    KEY_F7              = 296,
    KEY_F8              = 297,
    KEY_F9              = 298,
    KEY_F10             = 299,
    KEY_F11             = 300,
    KEY_F12             = 301,
    KEY_LEFT_SHIFT      = 340,
    KEY_LEFT_CONTROL    = 341,
    KEY_LEFT_ALT        = 342,
    KEY_LEFT_SUPER      = 343,
    KEY_RIGHT_SHIFT     = 344,
    KEY_RIGHT_CONTROL   = 345,
    KEY_RIGHT_ALT       = 346,
    KEY_RIGHT_SUPER     = 347
} KeyboardKey;

// Mouse buttons
typedef enum {
    MOUSE_BUTTON_LEFT    = 0,
    MOUSE_BUTTON_RIGHT   = 1,
    MOUSE_BUTTON_MIDDLE  = 2,
    MOUSE_BUTTON_SIDE    = 3,
    MOUSE_BUTTON_EXTRA   = 4,
    MOUSE_BUTTON_FORWARD = 5,
    MOUSE_BUTTON_BACK    = 6
} MouseButton;

// Camera projection
typedef enum {
    CAMERA_PERSPECTIVE = 0,
    CAMERA_ORTHOGRAPHIC
} CameraProjection;

// Camera system modes
typedef enum {
    CAMERA_CUSTOM = 0,
    CAMERA_FREE,
    CAMERA_ORBITAL,
    CAMERA_FIRST_PERSON,
    CAMERA_THIRD_PERSON
} CameraMode;

//----------------------------------------------------------------------------------
// Window and Frame Loop Functions
//----------------------------------------------------------------------------------
RLAPI void InitWindow(int width, int height, const char *title);
RLAPI void CloseWindow(void);
RLAPI bool WindowShouldClose(void);
RLAPI bool IsWindowReady(void);
RLAPI void SetTargetFPS(int fps);
RLAPI float GetFrameTime(void);
RLAPI double GetTime(void);
RLAPI int GetFPS(void);
RLAPI int GetScreenWidth(void);
RLAPI int GetScreenHeight(void);
RLAPI void SetConfigFlags(unsigned int flags);
RLAPI void SetTraceLogLevel(int logLevel);
RLAPI void BeginDrawing(void);
RLAPI void EndDrawing(void);
RLAPI void ClearBackground(Color color);
RLAPI void BeginMode2D(Camera2D camera);
RLAPI void EndMode2D(void);
RLAPI void BeginMode3D(Camera3D camera);
RLAPI void EndMode3D(void);

//----------------------------------------------------------------------------------
// Input-related Functions
//----------------------------------------------------------------------------------
RLAPI bool IsKeyPressed(int key);
RLAPI bool IsKeyDown(int key);
RLAPI bool IsKeyReleased(int key);
RLAPI bool IsKeyUp(int key);
RLAPI bool IsMouseButtonPressed(int button);
RLAPI bool IsMouseButtonDown(int button);
RLAPI bool IsMouseButtonReleased(int button);
RLAPI bool IsMouseButtonUp(int button);
RLAPI int GetMouseX(void);
RLAPI int GetMouseY(void);
RLAPI Vector2 GetMousePosition(void);
RLAPI float GetMouseWheelMove(void);

//----------------------------------------------------------------------------------
// Basic 2D & 3D Drawing Functions
//----------------------------------------------------------------------------------
RLAPI void DrawPixel(int posX, int posY, Color color);
RLAPI void DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color color);
RLAPI void DrawCircle(int centerX, int centerY, float radius, Color color);
RLAPI void DrawRectangle(int posX, int posY, int width, int height, Color color);
RLAPI void DrawRectangleRec(Rectangle rec, Color color);
RLAPI void DrawRectangleLines(int posX, int posY, int width, int height, Color color);
RLAPI void DrawText(const char *text, int posX, int posY, int fontSize, Color color);
RLAPI void DrawFPS(int posX, int posY);
RLAPI void DrawGrid(int slices, float spacing);
RLAPI void DrawCube(Vector3 position, float width, float height, float length, Color color);
RLAPI void DrawSphere(Vector3 centerPos, float radius, Color color);
RLAPI void DrawLine3D(Vector3 startPos, Vector3 endPos, Color color);

//----------------------------------------------------------------------------------
// Texture, Font, and Audio Functions
//----------------------------------------------------------------------------------
RLAPI Texture2D LoadTexture(const char *fileName);
RLAPI void UnloadTexture(Texture2D texture);
RLAPI void DrawTexture(Texture2D texture, int posX, int posY, Color tint);
RLAPI Font LoadFont(const char *fileName);
RLAPI void UnloadFont(Font font);
RLAPI void DrawTextEx(Font font, const char *text, Vector2 position, float fontSize, float spacing, Color tint);
RLAPI void InitAudioDevice(void);
RLAPI void CloseAudioDevice(void);
RLAPI bool IsAudioDeviceReady(void);
RLAPI Sound LoadSound(const char *fileName);
RLAPI void UnloadSound(Sound sound);
RLAPI void PlaySound(Sound sound);
RLAPI Music LoadMusicStream(const char *fileName);
RLAPI void UnloadMusicStream(Music music);
RLAPI void PlayMusicStream(Music music);
RLAPI void UpdateMusicStream(Music music);

#if defined(__cplusplus)
}
#endif

#endif // RAYLIB_H

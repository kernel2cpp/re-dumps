#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "imgui/imgui.h"
#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui/stb_image.h"
#include "Helper/images/LogoPIC.h"
#include "Helper/images/AIM1.h"
#include "Helper/images/AIM2.h"
#include "Helper/images/Bot.h"
#include "Helper/images/Enemy.h"
#include "patch/MemoryPatch.h"
#include "imgui/backends/imgui_impl_android.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "Helper/Includes.h"
#include "Helper/json.hpp"
#include "Helper/StrEnc.h"
#include "Helper/Tools.h"
#include "Helper/obfuscate.h"
#include "Helper/Items.h"
#include "Helper/Vector3.hpp"
#include "helper/android_native_app_glue.h"
#include "Substrate/SubstrateHook.h"
#include "base64/base64.h"
#include "SDK.hpp"
#include "TTF/CN.h"
#include "TTF/Icon.h"
#include "TTF/Iconcpp.h"
#include "TTF/Arabic.h"
#include "TTF/NIKE.h"

namespace Settings {static int Tab = 1;}
#include "shadowhook/shadowhook.h"
#include "patch/oxorany.h"

char extras[32];
static bool isEnglish = true;
ImFont* basic = nullptr;
ImFont* exe_right = nullptr;
ImFont *font;
bool Logo = true;
float accent_color[4] = { 0.300f, 0.220f, 0.750f, 1.000f };
#include <curl/curl.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>

using namespace SDK;
using json = nlohmann::json;
int gScreenWidth;
int gScreenHeight;

#include <jni.h>
#include <android/bitmap.h>
#include <GLES2/gl2.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <iostream>
#include <curl/curl.h>
bool SRCHUB = false;

#include <curl/curl.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/err.h>
#include <openssl/md5.h>

#include "Helper/UE4.h"
#include "xhook/xhook.h"

bool spawn;
bool ALIPROOOO = true;
bool SDKBP = true;

// --- PRO AIMBOT SETTINGS (V2) ---
bool isAimbotProOn = false;
int ProAimPriority = 1;      
float ProAimSmooth = 3.0f;   
float ProRecoilComp = 1.9f;  
float ProAimDistance = 200.0f; 
bool ProAutoBone = true;   
int ProTargetBoneIndex = 0;  
float ProFOVsize = 150.0f;

struct SkinSettings {
    bool Enabled = false;
    bool KillMessage = false; 
    uint32_t M416 = 0;
    uint32_t AKM = 0;
    uint32_t SCARL = 0;
    uint32_t Outfit = 0;
    uint32_t M762 = 0;
    uint32_t DP28 = 0;
    uint32_t AWM = 0;
    uint32_t UMP45 = 0;
    uint32_t Tommy = 0;
    uint32_t Vector = 0;
    uint32_t Bizon = 0;
    uint32_t P90 = 0;
    uint32_t M16A4 = 0;
    uint32_t Vehicle = 0;
};
SkinSettings MySkins;

void ApplySkin(ASTExtraShootWeapon* weapon, uint32_t skinID) {
    if (!weapon || skinID == 0) return;
    if (weapon->synData.Num() > 7) {
        weapon->synData[7].DefineID.TypeSpecificID = skinID;
    }
}

bool ALIPROSMALL = false;
bool is160fps;

struct TextureInfo { ImTextureID textureId; int x; int y; int w; int h; };
static TextureInfo textureInfo;

TextureInfo CreateTexture(const unsigned char* buf, int len) {
    TextureInfo image;
    unsigned char* image_data = stbi_load_from_memory(buf, len, &image.w, &image.h, NULL, 0);
    if (image_data == NULL) perror("Image not found");
    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.w, image.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);
    image.textureId = (ImTextureID)image_texture;
    return image;
}

TextureInfo LogoPIC, AIM1, AIM2, Bot, Enemy;

void InitTexture() {
    LogoPIC = CreateTexture(LogoPIC_data, sizeof(LogoPIC_data));
    AIM1    = CreateTexture(aim1_data,    sizeof(aim1_data));
    AIM2    = CreateTexture(aim2_data,    sizeof(aim2_data));
    Bot     = CreateTexture(Bot_data,     sizeof(Bot_data));
    Enemy   = CreateTexture(Enemy_data,   sizeof(Enemy_data));
}

uintptr_t GNames_Offset, GUObject_Offset, GetActorArray, GNativeAndroidApp_Offset, GEngine_Offset, RenderOffset, TouchArray, Actors_Offset;

android_app *g_App = nullptr;
bool initImGui = false;
int screenWidth1 = -1, screenWidth, screenHeight1 = -1, screenHeight;
float density = -1;

json items_data;
std::string EXP = "";
std::string KeySlot = "";
std::string g_Token, g_Auth;
bool bValid = false;

bool IsPlayerReal(const FString& PlayerUID) {
    return strlen(PlayerUID.ToString()) > 7;
}

#include "Helper/main/menucode.h"
#include "Helper/main/menucode2.h"
#include "Helper/main/AimFov.h"
#include "Helper/login.h"

FRotator ToRotator(FVector local, FVector target) {
    FVector rotation = UKismetMathLibrary::Subtract_VectorVector(local, target);
    float hyp = sqrt(rotation.X * rotation.X + rotation.Y * rotation.Y);
    FRotator newViewAngle = {0};
    newViewAngle.Pitch = -atan(rotation.Z / hyp) * (180.f / (float)3.14159265358979323846);
    newViewAngle.Yaw   =  atan(rotation.Y / rotation.X) * (180.f / (float)3.14159265358979323846);
    newViewAngle.Roll  = 0.f;
    if (rotation.X >= 0.f) newViewAngle.Yaw += 180.0f;
    return newViewAngle;
}

static USTExtraGameInstance *Instance = nullptr;

void NormalizeRotation(FRotator& Rot) {
    while (Rot.Yaw   >  180.f) Rot.Yaw   -= 360.f;
    while (Rot.Yaw   < -180.f) Rot.Yaw   += 360.f;
    while (Rot.Pitch >  180.f) Rot.Pitch -= 360.f;
    while (Rot.Pitch < -180.f) Rot.Pitch += 360.f;
    Rot.Roll = 0.f;
}

void SmoothAim(APlayerController* Controller, FRotator TargetRotation, float SmoothFactor) {
    if (!Controller) return;
    FRotator CurrentRotation = Controller->GetControlRotation();
    FRotator Delta;
    Delta.Pitch = TargetRotation.Pitch / SmoothFactor;
    Delta.Yaw   = TargetRotation.Yaw   / SmoothFactor;
    Delta.Roll  = 0.f;
    Controller->AddYawInput(Delta.Yaw);
    Controller->AddPitchInput(Delta.Pitch);
}

std::string getRegion() {
    if (std::ifstream("/data/data/com.tencent.ig").good())           return "Global Premium";
    if (std::ifstream("/data/data/com.pubg.krmobile").good())        return "Korea Premium";
    if (std::ifstream("/data/data/com.vng.pubgmobile").good())       return "Vietnam Premium";
    if (std::ifstream("/data/data/com.rekoo.pubgm").good())          return "Taiwan Premium";
    if (std::ifstream("/data/data/com.pubg.imobile").good())         return "BGMI Premium";
    if (std::ifstream("/data/data/com.tencent.tmgp.pubgmhd").good()) return "China Premium";
    return "Unknown Version";
}

#include <sys/time.h>
long GetTickCount64() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL);
}

int getFPS() {
    static int fps = 0;
    static long lastTime = 0;
    static int frameCount = 0;
    long currentTime = GetTickCount64();
    frameCount++;
    if (currentTime - lastTime >= 1000) {
        fps = frameCount;
        frameCount = 0;
        lastTime = currentTime;
    }
    return fps;
}

bool isInsideProFOV(int x, int y) {
    int circle_x = screenWidth / 2;
    int circle_y = screenHeight / 2;
    int rad = (int)ProFOVsize;
    return (x - circle_x) * (x - circle_x) + (y - circle_y) * (y - circle_y) <= rad * rad;
}

ASTExtraPlayerCharacter* GetTargetForProAim(ASTExtraPlayerController* localController, ASTExtraPlayerCharacter* localPlayer) {
    ASTExtraPlayerCharacter* result = nullptr;
    float maxDist = std::numeric_limits<float>::infinity();
    auto Actors = getActors();

    if (isObjectInvalid(localPlayer) || isObjectInvalid(localController)) return nullptr;
    auto CamMgr = localController->PlayerCameraManager;
    if (isObjectInvalid(CamMgr)) return nullptr; 

    for (const auto& Actor : Actors) {
        if (isObjectInvalid(Actor)) continue;

        if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
            auto Player = (ASTExtraPlayerCharacter*)Actor;
            
            float dist = localPlayer->GetDistanceTo(Player) / 100.0f;    
            if (dist > ProAimDistance) continue;
            if (Player->PlayerKey == localPlayer->PlayerKey) continue;
            if (Player->TeamID == localPlayer->TeamID) continue;
            if (Player->bDead || Player->Health <= 0.0f) continue;
            
            bool isBot = !IsPlayerReal(Player->PlayerUID);
            if (isAimIgonreBot && isBot) continue;

            ProTargetBoneIndex = 0; 
            if (ProAutoBone) {
                bool ok = false;
                if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("Head", {}), false))       { ProTargetBoneIndex = 1; ok = true; }
                else if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("pelvis", {}), false)){ ProTargetBoneIndex = 2; ok = true; }
                else if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("calf_l", {}), false)){ ProTargetBoneIndex = 3; ok = true; }
                else if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("calf_r", {}), false)){ ProTargetBoneIndex = 4; ok = true; }
                else if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("lowerarm_l", {}), false)) { ProTargetBoneIndex = 5; ok = true; }
                else if (localController->LineOfSightTo(CamMgr, Player->GetBonePos("lowerarm_r", {}), false)) { ProTargetBoneIndex = 6; ok = true; }
                
                if (!ok) continue; 
            }

            if (ProAimPriority == 0) { 
                if (dist < maxDist) {
                    maxDist = dist;
                    result = Player;
                }
            } 
            else if (ProAimPriority == 1) { 
                FVector Root = Player->GetBonePos("Root", {});
                FVector Head = Player->GetBonePos("Head", {});
                FVector2D RootSc, HeadSc;

                if (W2S(Root, &RootSc) && W2S(Head, &HeadSc)) {
                    float height = abs(HeadSc.Y - RootSc.Y);
                    float width = height * 0.65f;
                    FVector middlePoint = {HeadSc.X + (width / 2), HeadSc.Y + (height / 2), 0};
                    
                    if (isInsideProFOV((int)middlePoint.X, (int)middlePoint.Y)) {
                        FVector2D v2Middle = FVector2D((float)(screenWidth / 2), (float)(screenHeight / 2));
                        FVector2D v2Loc = FVector2D(middlePoint.X, middlePoint.Y);
                        float screenDist = FVector2D::Distance(v2Middle, v2Loc);
                        
                        if (screenDist < maxDist) {
                            maxDist = screenDist;
                            result = Player;
                        }                           
                    }
                }
            }                
        }
    }    
    return result;
}

// ==========================================
// --- CUSTOM MODERN UI COMPONENTS ---
// ==========================================

bool CustomCheckbox(const char* label, bool* v) {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    float square_sz = ImGui::GetFrameHeight() * 1.0f;
    float spacing = style.ItemInnerSpacing.x;
    ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);
    float total_width = square_sz + spacing + label_size.x;
    float total_height = square_sz > label_size.y ? square_sz : label_size.y;

    ImGui::InvisibleButton(label, ImVec2(total_width, total_height));
    bool pressed = ImGui::IsItemClicked();
    if (pressed) *v = !(*v);

    bool hovered = ImGui::IsItemHovered();
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 check_bb_min = pos;
    ImVec2 check_bb_max = ImVec2(pos.x + square_sz, pos.y + square_sz);

    ImU32 border_col = *v ? IM_COL32(35, 100, 255, 255) : (hovered ? IM_COL32(100, 100, 120, 255) : IM_COL32(60, 65, 80, 255));
    draw_list->AddRect(check_bb_min, check_bb_max, border_col, 6.0f, 0, 2.0f);
    
    if (*v) {
        draw_list->AddRectFilled(ImVec2(check_bb_min.x + 2, check_bb_min.y + 2), ImVec2(check_bb_max.x - 2, check_bb_max.y - 2), IM_COL32(35, 100, 255, 255), 4.0f);
        ImU32 check_col = IM_COL32(255, 255, 255, 255);
        ImVec2 p1 = ImVec2(check_bb_min.x + square_sz * 0.25f, check_bb_min.y + square_sz * 0.5f);
        ImVec2 p2 = ImVec2(check_bb_min.x + square_sz * 0.45f, check_bb_min.y + square_sz * 0.7f);
        ImVec2 p3 = ImVec2(check_bb_min.x + square_sz * 0.8f, check_bb_min.y + square_sz * 0.35f);
        draw_list->AddLine(p1, p2, check_col, 2.5f);
        draw_list->AddLine(p2, p3, check_col, 2.5f);
    }

    if (label_size.x > 0.0f) {
        draw_list->AddText(ImVec2(check_bb_max.x + spacing, pos.y + (square_sz - label_size.y) * 0.5f), ImGui::GetColorU32(ImGuiCol_Text), label);
    }
    return pressed;
}

bool DrawPillTab(const char* icon, const char* label, int tabID, ImFont* iconFont) {
    bool active = (Settings::Tab == tabID);
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 size = ImVec2(ImGui::GetContentRegionAvail().x, 50.0f);
    
    ImGui::InvisibleButton(label, size);
    bool clicked = ImGui::IsItemClicked();
    if (clicked) Settings::Tab = tabID;

    bool hovered = ImGui::IsItemHovered();

    static float hoverAlpha = 0.0f;
    if (hovered && !active) hoverAlpha += ImGui::GetIO().DeltaTime * 8.0f;
    else if (!hovered && !active) hoverAlpha -= ImGui::GetIO().DeltaTime * 8.0f;
    if (hoverAlpha > 1.0f) hoverAlpha = 1.0f;
    if (hoverAlpha < 0.0f) hoverAlpha = 0.0f;

    ImU32 bg_col = active ? IM_COL32(35, 100, 255, 255) : IM_COL32(20, 24, 34, (int)(255 * hoverAlpha));
    draw_list->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), bg_col, 12.0f);

    ImU32 text_col = active ? IM_COL32(255, 255, 255, 255) : IM_COL32(150, 150, 160, 255);
    
    ImGui::PushFont(iconFont);
    ImVec2 icon_size = ImGui::CalcTextSize(icon);
    draw_list->AddText(ImVec2(pos.x + 15, pos.y + (size.y - icon_size.y) * 0.5f), text_col, icon);
    ImGui::PopFont();

    ImVec2 text_size = ImGui::CalcTextSize(label);
    draw_list->AddText(ImVec2(pos.x + 45, pos.y + (size.y - text_size.y) * 0.5f), text_col, label);

    return clicked;
}

void DrawESP(ImDrawList *draw) {
    static ImVec2 logoPos(20.0f, 80.0f);
    static bool logoPosInitialized = false;
    if (!logoPosInitialized) {
        logoPos = ImVec2(screenWidth * 0.02f, screenHeight * 0.12f);
        logoPosInitialized = true;
    }
    ImGui::SetNextWindowPos(logoPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(75.0f, 75.0f), ImGuiCond_Always);
    if (ImGui::Begin("##logo", nullptr, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) {
        ImGui::PushStyleColor(ImGuiCol_Button, {0,0,0,0});
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, {0,0,0,0});
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, {0,0,0,0});
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.f);
        ImGui::ImageButton(LogoPIC.textureId, ImVec2(65, 65));
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 4.0f)) {
            logoPos.x += ImGui::GetIO().MouseDelta.x;
            logoPos.y += ImGui::GetIO().MouseDelta.y;
        }
        if (ImGui::IsItemDeactivated() && !ImGui::IsMouseDragging(ImGuiMouseButton_Left, 4.0f)) {
            if (ImGui::IsItemHovered()) CROZN_XDD = true;
        }
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar();
    }
    ImGui::End();

    if (!g_Token.empty() && !g_Auth.empty() && g_Token == g_Auth) {
        auto DrawShadowText = [&](float size, ImVec2 pos, ImU32 color, const char* text) {
            draw->AddText(exe_right, size, {pos.x + 1.f, pos.y + 1.f}, IM_COL32(0, 0, 0, 220), text);
            draw->AddText(exe_right, size, pos, color, text);
        };

        float x = (float)screenWidth  / 30.0f;
        float y = (float)screenHeight / 14.0f;

        ImU32 titleColor  = IM_COL32(50, 255, 100, 255);  
        ImU32 whiteColor  = IM_COL32(240, 240, 240, 255); 
        ImU32 timeColor   = IM_COL32(255, 200, 0, 255);   
        ImU32 yellowColor = IM_COL32(255, 255, 0, 255);   
        ImU32 redColor    = IM_COL32(255, 100, 100, 255); 
        ImU32 cyanColor   = IM_COL32(0, 255, 255, 255);   

        DrawShadowText(16.0f, {x, y}, titleColor, "CONTRA HAX 4.6 : 64BIT");

        time_t rawtime;
        struct tm * timeinfo;
        char timeText[64];
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        strftime(timeText, sizeof(timeText), "Time : %I:%M:%S %p", timeinfo); 
        DrawShadowText(14.0f, {x, y + 20.0f}, timeColor, timeText);

        static char deviceModel[128] = "";
        if (deviceModel[0] == '\0') __system_property_get("ro.product.model", deviceModel);
        char modelText[256];
        snprintf(modelText, sizeof(modelText), "Device : %s", deviceModel);
        DrawShadowText(14.0f, {x, y + 40.0f}, yellowColor, modelText);

        bool isRoot = (getuid() == 0);
        std::string rootStatus = isRoot ? "Mode : Root" : "Mode : Non-Root";
        ImU32 rootColor = isRoot ? titleColor : redColor; 
        DrawShadowText(14.0f, {x, y + 60.0f}, rootColor, rootStatus.c_str());

        std::string verText = "Version : " + getRegion();
        DrawShadowText(14.0f, {x, y + 80.0f}, whiteColor, verText.c_str());

        char fpsText[64];
        snprintf(fpsText, sizeof(fpsText), "FPS : %d", getFPS());
        ImU32 fpsColor = (getFPS() < 30) ? redColor : whiteColor; 
        DrawShadowText(14.0f, {x, y + 100.0f}, fpsColor, fpsText);

        std::string activeFeatureText = "Feature : ";
        ImU32 featureColor = cyanColor; 
        if (isAimbotOn)    activeFeatureText += " AIM ";
        if (isAimbotProOn) activeFeatureText += " PRO AIM ";
        if (activeFeatureText == "Feature : ") {
            activeFeatureText += "None";
            featureColor = whiteColor; 
        }
        DrawShadowText(14.0f, {x, y + 120.0f}, featureColor, activeFeatureText.c_str());

        float botX = (float)screenWidth / 60.0f;
        float botY = (float)screenHeight - 80.0f; 

        DrawShadowText(14.0f, {botX, botY}, titleColor, "Telegram : @uncodekernel");
        std::string sEXP = "Powered By : @SPARK_MT  |  License: " + EXP;
        DrawShadowText(14.0f, {botX, botY + 20.0f}, whiteColor, sEXP.c_str());

        if (isAimbotOn) {
            draw->AddCircle(ImVec2(screenWidth / 2, screenHeight / 2), FOVsize, IM_COL32(255, 0, 0, 255), 100, 1.0f);
        }
        if (isAimbotProOn) {
            draw->AddCircle(ImVec2(screenWidth / 2, screenHeight / 2), ProFOVsize, IM_COL32(255, 255, 0, 255), 100, 1.0f);
        }

        if (is120fps) {
            if (!Instance) Instance = UObject::FindObject<USTExtraGameInstance>("STExtraGameInstance Transient.UAEGameEngine_1.STExtraGameInstance_1");
            if (Instance) {
                auto& UserSettings = Instance->UserDetailSetting;
                UserSettings.PUBGDeviceFPSDef = UserSettings.PUBGDeviceFPSLow = UserSettings.PUBGDeviceFPSMid = 120;
                UserSettings.PUBGDeviceFPSHigh = UserSettings.PUBGDeviceFPSHDR = UserSettings.PUBGDeviceFPSUltralHigh = 120;
                UserSettings.DeviceMaxQualityLevel = 3;
            }
        }

        auto Actors = getActors();
        if (Actors.empty()) return;

        int totalEnemies = 0, totalBots = 0;
        ASTExtraPlayerCharacter* localPlayer = nullptr;
        ASTExtraPlayerController* localController = nullptr;

        for (const auto& Actor : Actors) {
            if (!isObjectInvalid(Actor) && Actor->IsA(ASTExtraPlayerController::StaticClass())) {
                localController = (ASTExtraPlayerController*)Actor;
                break;
            }
        }

        if (localController) {
            for (const auto& Actor : Actors) {
                if (!isObjectInvalid(Actor) && Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                    auto Player = (ASTExtraPlayerCharacter*)Actor;
                    if (Player->PlayerKey == localController->PlayerKey) {
                        localPlayer = Player;
                        break;
                    }
                }
            }

            if (localPlayer) {
                if (isIpadeView) localPlayer->ThirdPersonCameraComponent->SetFieldOfView((float)ipadeViewSize);
                if (localPlayer->PartHitComponent) {
                    auto angles = localPlayer->PartHitComponent->ConfigCollisionDistSqAngles;
                    for (int i = 0; i < angles.Num(); ++i) angles[i].Angle = 90.f;
                    localPlayer->PartHitComponent->ConfigCollisionDistSqAngles = angles;
                }

                if (isAimbotOn) {
                    ASTExtraPlayerCharacter *Target = GetTargetForAim();
                    if (Target) {
                        bool triggerOk = false;
                        if (aimbotmode == 0) triggerOk = localPlayer->bIsWeaponFiring;
                        else if (aimbotmode == 1) triggerOk = localPlayer->bIsGunADS;
                        else if (aimbotmode == 2) triggerOk = localPlayer->bIsWeaponFiring && localPlayer->bIsGunADS;
                        else if (aimbotmode == 3) triggerOk = localPlayer->bIsWeaponFiring || localPlayer->bIsGunADS;
                        else triggerOk = true;

                        if (triggerOk) {
                            FVector targetAimPos = Target->GetBonePos("Head", {});
                            if (isAimTarget == EAimTarget::Chest) targetAimPos.Z -= 50.0f;
                            
                            auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
                            if (WeaponManagerComponent) {
                                auto propSlot = WeaponManagerComponent->GetCurrentUsingPropSlot();
                                if ((int) propSlot.GetValue() >= 1 && (int) propSlot.GetValue() <= 3) {
                                    auto CurrentWeaponReplicated = (ASTExtraShootWeapon *) WeaponManagerComponent->CurrentWeaponReplicated;
                                    if (CurrentWeaponReplicated) {
                                        auto ShootWeaponComponent = CurrentWeaponReplicated->ShootWeaponComponent;
                                        if (ShootWeaponComponent) {
                                            UShootWeaponEntity *ShootWeaponEntityComponent = ShootWeaponComponent->ShootWeaponEntityComponent;
                                            if (ShootWeaponEntityComponent) {
                                                ASTExtraVehicleBase *CurrentVehicle = Target->CurrentVehicle;
                                                if (CurrentVehicle) {
                                                    FVector LinearVelocity = CurrentVehicle->ReplicatedMovement.LinearVelocity;
                                                    float dist = localPlayer->GetDistanceTo(Target);
                                                    auto timeToTravel = dist / ShootWeaponEntityComponent->BulletFireSpeed;
                                                    targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(LinearVelocity, timeToTravel));
                                                } else {
                                                    FVector Velocity = Target->GetVelocity();
                                                    float dist = localPlayer->GetDistanceTo(Target);
                                                    auto timeToTravel = dist / ShootWeaponEntityComponent->BulletFireSpeed;
                                                    targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(Velocity, timeToTravel));
                                                }
                                                if (isAimRecoil && g_LocalPlayer->bIsGunADS && g_LocalPlayer->bIsWeaponFiring) {
                                                    float dist = g_LocalPlayer->GetDistanceTo(Target) / 100.f;
                                                    targetAimPos.Z -= dist * isRecc;
                                                }
                                                FVector fDir = UKismetMathLibrary::Subtract_VectorVector(targetAimPos, g_LocalController->PlayerCameraManager->CameraCache.POV.Location);
                                                FRotator TargetRotation = UKismetMathLibrary::Conv_VectorToRotator(fDir);
                                                FRotator CurrentRotation = localController->PlayerCameraManager->CameraCache.POV.Rotation;
                                                FRotator Delta;
                                                Delta.Pitch = TargetRotation.Pitch - CurrentRotation.Pitch;
                                                Delta.Yaw = TargetRotation.Yaw - CurrentRotation.Yaw;
                                                Delta.Roll = TargetRotation.Roll - CurrentRotation.Roll;
                                                NormalizeRotation(Delta);
                                                if (AimSmooth <= 0) AimSmooth = 0.500f;
                                                SmoothAim(localController, Delta, AimSmooth);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                if (isAimbotProOn) { 
                    ASTExtraPlayerCharacter* target = GetTargetForProAim(localController, localPlayer);
                    if (target && !isObjectInvalid(target) && !isObjectInvalid(localController) && !isObjectInvalid(localPlayer)) {
                        bool doAim = false;
                        switch (aimbotmode) { 
                            case 0: doAim = localPlayer->bIsWeaponFiring; break;
                            case 1: doAim = localPlayer->bIsGunADS; break;
                            case 2: doAim = localPlayer->bIsWeaponFiring && localPlayer->bIsGunADS; break;
                            case 3: doAim = localPlayer->bIsWeaponFiring || localPlayer->bIsGunADS; break;
                            default: doAim = true; break;
                        }
                        if (doAim) {
                            FVector targetAimPos;
                            switch(ProTargetBoneIndex) {
                                case 1: targetAimPos = target->GetBonePos("Head", {}); break;
                                case 2: targetAimPos = target->GetBonePos("pelvis", {}); break;
                                case 3: targetAimPos = target->GetBonePos("calf_l", {}); break;
                                case 4: targetAimPos = target->GetBonePos("calf_r", {}); break;
                                case 5: targetAimPos = target->GetBonePos("lowerarm_l", {}); break;
                                case 6: targetAimPos = target->GetBonePos("lowerarm_r", {}); break;
                                default: targetAimPos = target->GetBonePos("Head", {}); break; 
                            }
                            auto wm = localPlayer->WeaponManagerComponent;
                            if (wm && !isObjectInvalid(wm)) {
                                auto slot = wm->GetCurrentUsingPropSlot();
                                if ((int)slot.GetValue() >= 1 && (int)slot.GetValue() <= 3) {
                                    auto weapon = static_cast<ASTExtraShootWeapon*>(wm->CurrentWeaponReplicated);
                                    if (weapon && !isObjectInvalid(weapon) && weapon->ShootWeaponComponent) {
                                        UShootWeaponEntity* entity = weapon->ShootWeaponComponent->ShootWeaponEntityComponent;
                                        auto CamMgr = localController->PlayerCameraManager;
                                        if (entity && CamMgr && !isObjectInvalid(CamMgr)) {
                                            float dist = localPlayer->GetDistanceTo(target);
                                            float tTravel = dist / entity->BulletRange; 
                                            
                                            ASTExtraVehicleBase* veh = target->CurrentVehicle;
                                            if (veh && !isObjectInvalid(veh)) {
                                                FVector vVel = veh->ReplicatedMovement.LinearVelocity;
                                                targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(vVel, tTravel));
                                            } else {
                                                FVector pVel = target->GetVelocity();
                                                targetAimPos = UKismetMathLibrary::Add_VectorVector(targetAimPos, UKismetMathLibrary::Multiply_VectorFloat(pVel, tTravel));
                                            }
                                            FVector fDir = UKismetMathLibrary::Subtract_VectorVector(targetAimPos, CamMgr->CameraCache.POV.Location);
                                            FRotator Yaptr = UKismetMathLibrary::Conv_VectorToRotator(fDir);
                                            FRotator CamRot = CamMgr->CameraCache.POV.Rotation;
                                            Yaptr.Pitch -= CamRot.Pitch;
                                            Yaptr.Yaw -= CamRot.Yaw;
                                            NormalizeRotation(Yaptr); 
                                            float smooth = ProAimSmooth > 0.1f ? ProAimSmooth : 1.0f; 
                                            FRotator currentControlRot = localController->GetControlRotation();
                                            currentControlRot.Pitch += Yaptr.Pitch / smooth;
                                            currentControlRot.Yaw += Yaptr.Yaw / smooth;
                                            currentControlRot.Roll = 0.f;
                                            localController->SetControlRotation(currentControlRot, "");
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                for (const auto& Actor : Actors) {
                    if (isObjectInvalid(Actor)) continue;

                    if (Actor->IsA(ASTExtraPlayerCharacter::StaticClass())) {
                        auto player = (ASTExtraPlayerCharacter*)Actor;
                        if (player->PlayerKey == localController->PlayerKey || player->TeamID == localController->TeamID || player->bDead) continue;

                        float dist = localPlayer->GetDistanceTo(player) * 0.01f;
                        if (dist > 500.f) continue;

                        bool isBot = !IsPlayerReal(player->PlayerUID);
                        if (isNoBot && isBot) continue;
                        isBot ? ++totalBots : ++totalEnemies;

                        bool hasLOS = localController->LineOfSightTo(player, {0,0,0}, true);
                        ImU32 boxColor = hasLOS ? IM_COL32(255,255,255,255) : IM_COL32(0,255,0,255);

                        static const char* kBones[] = {
                            "Head","upperarm_r","lowerarm_r","hand_r","upperarm_l","lowerarm_l","hand_l",
                            "thigh_l","calf_l","foot_l","thigh_r","calf_r","foot_r","neck_01","pelvis","Root"
                        };
                        std::unordered_map<std::string, ImVec2> sc;
                        bool ok = true;
                        for (const char* name : kBones) {
                            FVector world = player->GetBonePos(FName(name), {});
                            ImVec2 screen;
                            if (!W2S(world, reinterpret_cast<FVector2D*>(&screen))) { ok = false; break; }
                            sc[name] = screen;
                        }
                        if (!ok) continue;

                        ImVec2 headSC = sc["Head"];
                        ImVec2 rootSC = sc["Root"];
                        float  boxH   = fabsf(headSC.y - rootSC.y);
                        float  boxW   = boxH * 0.45f;

                        if (MySkins.Enabled && g_LocalPlayer) {
                            auto WeaponMgr = g_LocalPlayer->WeaponManagerComponent;
                            if (WeaponMgr && WeaponMgr->CurrentWeaponReplicated) {
                                auto curWeapon = (ASTExtraShootWeapon*)WeaponMgr->CurrentWeaponReplicated;
                                int id = curWeapon->GetWeaponID();
                                if (id == 101004) ApplySkin(curWeapon, MySkins.M416);
                                if (id == 101001) ApplySkin(curWeapon, MySkins.AKM);  
                                if (id == 101003) ApplySkin(curWeapon, MySkins.SCARL); 
                                if (id == 101008) ApplySkin(curWeapon, MySkins.M762);  
                                if (id == 105002) ApplySkin(curWeapon, MySkins.DP28);  
                                if (id == 103003) ApplySkin(curWeapon, MySkins.AWM);   
                                if (id == 102002) ApplySkin(curWeapon, MySkins.UMP45); 
                                if (id == 102004) ApplySkin(curWeapon, MySkins.Tommy); 
                                if (id == 102003) ApplySkin(curWeapon, MySkins.Vector);
                                if (id == 102005) ApplySkin(curWeapon, MySkins.Bizon); 
                                if (id == 102105) ApplySkin(curWeapon, MySkins.P90);   
                                if (id == 101002) ApplySkin(curWeapon, MySkins.M16A4); 
                            }
                        }

                        if (ALIPROSMALL) {
                            auto WeaponManagerComponent = localPlayer->WeaponManagerComponent;
                            if (WeaponManagerComponent) {
                                auto CurrentWeaponReplicated = (ASTExtraShootWeapon *)WeaponManagerComponent->CurrentWeaponReplicated;
                                if (CurrentWeaponReplicated) {
                                    auto ShootWeaponEntityComp = CurrentWeaponReplicated->ShootWeaponEntityComp;
                                    if (ShootWeaponEntityComp) ShootWeaponEntityComp->GameDeviationFactor = 0.0f;
                                }
                            }
                        }

                        int Colorhealth, healthOutline, radarcolor, ColorEspAlert, alertcol;
                        ImU32 NameColor;
                        if (player->bEnsure) {
                            Colorhealth = IM_COL32(0, 255, 0, 120); ColorEspAlert = IM_COL32(154, 255, 60, 225);
                            healthOutline = IM_COL32(255, 255, 255, 255); radarcolor = IM_COL32(154, 255, 60, 255);
                            alertcol = IM_COL32(0, 255, 0, 200); NameColor = IM_COL32(0, 255, 0, 255);
                        } else {
                            Colorhealth = IM_COL32(255, 0, 255, 120); ColorEspAlert = IM_COL32(171, 0, 169, 225);
                            healthOutline = IM_COL32(255, 255, 255, 255); radarcolor = IM_COL32(154, 255, 60, 255);
                            alertcol = IM_COL32(255, 0, 255, 200); NameColor = IM_COL32(255, 255, 255, 255);
                        }

                        if (isPlayerLine || isAllEsp) draw->AddLine({(float)screenWidth / 2.f, 105.f}, {headSC.x, headSC.y - boxH * 0.15f}, IM_COL32(255,255,255,255), 0.f);
                        if (isPlayerBox || isAllEsp) {
                            ImVec2 tl = {headSC.x - boxW / 2.f, headSC.y - boxH * 0.05f};
                            ImVec2 br = {tl.x + boxW, tl.y + boxH};
                            draw->AddRect(tl, br, boxColor, 1.0f);
                        }
                        if (isSkeleton || isAllEsp) {
                            float headSize = 3.0f - dist * 0.03f;
                            draw->AddCircle(sc.at("Head"), headSize, boxColor, 0, 1.0f);
                            static const std::pair<const char*,const char*> kBonePairs[] = {
                                {"upperarm_r","neck_01"},{"upperarm_l","neck_01"},{"upperarm_r","lowerarm_r"},{"lowerarm_r","hand_r"},
                                {"upperarm_l","lowerarm_l"},{"lowerarm_l","hand_l"},{"thigh_r","thigh_l"},{"thigh_l","calf_l"},
                                {"calf_l","foot_l"},{"thigh_r","calf_r"},{"calf_r","foot_r"},{"neck_01","pelvis"},{"neck_01","Head"},
                            };
                            for (const auto& [a,b] : kBonePairs) {
                                auto ia = sc.find(a), ib = sc.find(b);
                                if (ia != sc.end() && ib != sc.end()) draw->AddLine(ia->second, ib->second, boxColor, 1.0f);
                            }
                        }
                        if (isPlayerHealth) {
                            int CurHP = (int)std::max(0, std::min((int)player->Health, 100));
                            int MaxHP = 100;
                            long HPColor;
                            if (player->Health < 25) HPColor = IM_COL32(255, 0, 0, 70);
                            else if (player->Health < 50) HPColor = IM_COL32(255, 165, 0, 70);
                            else if (player->Health < 75) HPColor = IM_COL32(220, 255, 0, 70);
                            else HPColor = Colorhealth;
                            if (player->Health == 0.0f && !player->bDead) {
                                HPColor = IM_COL32(255, 255, 0, 255);
                                CurHP = (int)std::max(0, std::min((int)player->NearDeathBreath, 100));
                                if (player->NearDeatchComponent) MaxHP = 100;
                            }
                            float boxWidth = density / 1.6f;
                            boxWidth -= std::min(((boxWidth / 2) / 0.001f) * dist, boxWidth / 2);
                            float boxHeight = boxWidth * 0.15f;
                            ImVec2 vStart = {headSC.x - (boxWidth / 2), headSC.y - (boxHeight * 2.001f)};
                            ImVec2 vEndFilled = {vStart.x + (CurHP * boxWidth / MaxHP), vStart.y + boxHeight};
                            ImVec2 vEndRect = {vStart.x + boxWidth, vStart.y + boxHeight};
                            draw->AddRectFilledMultiColor(vStart, vEndFilled, IM_COL32(255, 255, 0, 255), HPColor, HPColor, IM_COL32(0, 0, 0, 155));
                            draw->AddRect(vStart, vEndRect, healthOutline, 1.0f);
                        }
                        if (isName) {
                            std::string label = isBot ? "BOT" : player->PlayerName.ToString();
                            float fontSize = 12.0f; 
                            ImVec2 textSize = exe_right->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label.c_str());
                            float boxWidth = density / 1.6f;
                            boxWidth -= std::min(((boxWidth / 2) / 0.001f) * dist, boxWidth / 2);
                            float boxHeight = boxWidth * 0.15f;
                            float healthBarTopY = headSC.y - (boxHeight * 2.001f);
                            float healthBarCenterY = healthBarTopY + (boxHeight / 2.0f);
                            ImVec2 textPos = ImVec2(headSC.x - (textSize.x / 2.0f), healthBarCenterY - (textSize.y / 2.0f));
                            draw->AddText(exe_right, fontSize, ImVec2(textPos.x + 1.0f, textPos.y + 1.0f), IM_COL32(0, 0, 0, 255), label.c_str());
                            draw->AddText(exe_right, fontSize, textPos, IM_COL32(255, 255, 255, 255), label.c_str());
                        }
                        if (isDistance) {
                            char buf[16]; snprintf(buf, sizeof(buf), "%dm", (int)dist);
                            ImVec2 textPos = ImVec2(rootSC.x, rootSC.y + 5.f);
                            ImVec2 textSize = ImGui::CalcTextSize(buf);
                            textPos.x -= textSize.x / 2;
                            draw->AddText(exe_right, density / 22.f, textPos, IM_COL32(255, 255, 255, 255), buf);
                        }
                    }
                    else if (isVehicles && Actor->IsA(ASTExtraVehicleBase::StaticClass())) { 
                        auto Vehicle = (ASTExtraVehicleBase *)Actor; 
                        if (!Vehicle->Mesh) continue;
                        int CurHP = (int) std::max(0, std::min((int) Vehicle->VehicleCommon->HP, (int) Vehicle->VehicleCommon->HPMax));
                        int MaxHP = (int) Vehicle->VehicleCommon->HPMax;
                        long curHP_Color = IM_COL32(std::min(((510 * (MaxHP - CurHP)) / MaxHP), 255), std::min(((510 * CurHP) / MaxHP), 255), 0, 155);
                        float Distance = Vehicle->GetDistanceTo(localPlayer) / 100.f;
                        if (Distance > 300.0f) continue;
                        FVector2D vehiclePos;
                        if (W2S(Vehicle->K2_GetActorLocation(), &vehiclePos)) {
                            auto mWidthScale = std::min(0.10f * Distance, 50.f);
                            auto mWidth = 70.f - mWidthScale;
                            auto mHeight = mWidth * 0.15f;
                            std::string s = GetVehicleName(Vehicle);
                            s += ICON_FA_CAR" (" + std::to_string((int)Distance) + ")";
                            draw->AddText(NULL, ((float)density / 22.0f) * 0.7f, {vehiclePos.X - (mWidth / 2), vehiclePos.Y}, IM_COL32(0, 0, 0, 255), s.c_str());
                            std::string sf = "(Fuel:" + std::to_string((int)(100 * Vehicle->VehicleCommon->Fuel / Vehicle->VehicleCommon->FuelMax)) + ")";
                            draw->AddText(NULL, ((float)density / 19.0f) * 0.7f, {vehiclePos.X - (mWidth / 2), vehiclePos.Y + 15.f}, IM_COL32(0, 0, 0, 255), sf.c_str());
                            ImVec2 vStart = {vehiclePos.X - (mWidth / 2), vehiclePos.Y - (mHeight * 1.5f)};
                            ImVec2 vEndFilled = {vStart.x + (CurHP * mWidth / MaxHP), vStart.y + mHeight};
                            ImVec2 vEndRect = {vStart.x + mWidth, vStart.y + mHeight};
                            draw->AddRectFilled(vStart, vEndFilled, curHP_Color, 3.2f, 240);
                            draw->AddRect(vStart, vEndRect, IM_COL32(000, 000, 000, 255), 3.2f, 240);
                        }
                    }
                    else if (isAirdropPlan && Actor->IsA(AAirDropPlane::StaticClass())) {
                        auto plane = (AAirDropPlane*)Actor;
                        if (!plane->RootComponent) continue;
                        FVector2D pos;
                        if (!W2S(plane->K2_GetActorLocation(), &pos)) continue;
                        float dist = plane->GetDistanceTo(localPlayer) / 100.f;
                        char buf[32]; snprintf(buf, sizeof(buf), "Plane [%dM]", (int)dist);
                        draw->AddText(exe_right, 15.f, {pos.X, pos.Y}, IM_COL32(255,255,255,255), buf);
                    }
                    else if (isgraned && Actor->IsA(ASTExtraGrenadeBase::StaticClass())) {
                        auto grenade = (ASTExtraGrenadeBase*)Actor;
                        if (!grenade->RootComponent) continue;
                        float dist = grenade->GetDistanceTo(localPlayer) / 70.f;
                        if (dist > 100.f) continue;
                        FVector2D pos;
                        if (!W2S(grenade->K2_GetActorLocation(), &pos)) continue;
                        char buf[48]; snprintf(buf, sizeof(buf), "Throwable - %dm", (int)dist);
                        draw->AddText(exe_right, density / 25.f, {pos.X, pos.Y}, IM_COL32(255,0,0,255), buf);
                    }
                    else if (isAirDrop && Actor->IsA(AAirDropBoxActor::StaticClass())) {
                        auto drop = (AAirDropBoxActor*)Actor;
                        if (!drop->RootComponent) continue;
                        float dist = drop->GetDistanceTo(localPlayer) / 100.f;
                        if (dist > 1000.f) continue;
                        FVector2D pos;
                        if (!W2S(drop->K2_GetActorLocation(), &pos)) continue;
                        char buf[32]; snprintf(buf, sizeof(buf), "AirDrop [%dM]", (int)dist);
                        draw->AddText(exe_right, 15.f, {pos.X, pos.Y}, IM_COL32(255,255,255,255), buf);
                    }
                    else if (isLootBox && Actor->IsA(APickUpListWrapperActor::StaticClass())) {
                        auto loot = (APickUpListWrapperActor*)Actor;
                        if (!loot->RootComponent) continue;
                        float dist = loot->GetDistanceTo(localPlayer) / 100.f;
                        if (dist > 40.f) continue;
                        FVector2D pos;
                        if (!W2S(loot->K2_GetActorLocation(), &pos)) continue;
                        char buf[32]; snprintf(buf, sizeof(buf), "Lootbox %dm", (int)dist);
                        draw->AddText(exe_right, density / 28.f, {pos.X, pos.Y}, IM_COL32(255,255,255,255), buf);
                    }
                    else if (Actor->IsA(ASTExtraGameStateBase::StaticClass())) {
                        auto gs = (ASTExtraGameStateBase*)Actor;
                        if (isgameinfo) {
                            char buf[128];
                            snprintf(buf, sizeof(buf), "Players : %d | Time : %ds", (int)gs->PlayerNum, (int)gs->ElapsedTime);
                            draw->AddText(nullptr, density / 20.f, {(float)screenWidth / 120 + screenWidth / 40, 525.f}, IM_COL32(255,255,255,255), buf);
                        }
                        if ((int)gs->AliveTeamNum == 1) {
                            const char* kWin = "Winner Winner Chicken Dinner!\nOwner - @SPARK_MT";
                            draw->AddText(nullptr, density / 16.f, {(float)screenWidth / 2.f - 100.f, 560.f}, IM_COL32(25,255,64,255), kWin);
                        }
                    }
                    else if (Actor->IsA(APickUpWrapperActor::StaticClass())) {
                        auto PickUp = (APickUpWrapperActor *) Actor;
                        if (Items[PickUp->DefineID.TypeSpecificID]) {
                            auto RootComponent = PickUp->RootComponent;
                            if (!RootComponent) continue;
                            float Distance = PickUp->GetDistanceTo(localPlayer) / 100.f;
                            FVector2D itemPos;
                            if (W2S(PickUp->K2_GetActorLocation(), &itemPos)) {
                                std::string s;
                                uint32_t tc = 0xFF000000;
                                for (auto &category : items_data) {
                                    for (auto &item : category["Items"]) {
                                        if (item["itemId"] == PickUp->DefineID.TypeSpecificID) {
                                            s = item["itemName"].get<std::string>();
                                            tc = strtoul(item["itemTextColor"].get<std::string>().c_str(), 0, 16);
                                            break;
                                        }
                                    }
                                }
                                s += " - " + std::to_string((int) Distance) + "m";
                                draw->AddText(exe_right, ((float) density / 25.0f), {itemPos.X, itemPos.Y}, tc, s.c_str());
                            }
                        }
                    }
                }

                g_LocalController = localController;
                g_LocalPlayer     = localPlayer;
                

                // Draggable visual-only AIM image. It does not enable or change gameplay features.
                static ImVec2 aimImagePos(900.0f, 100.0f);
                ImGui::SetNextWindowPos(aimImagePos, ImGuiCond_Always);
                ImGui::SetNextWindowSize(ImVec2(78.0f, 78.0f), ImGuiCond_Always);
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
                if (ImGui::Begin("##AIM-IMAGE-VISUAL",
                                 nullptr,
                                 ImGuiWindowFlags_NoBackground |
                                 ImGuiWindowFlags_NoDecoration |
                                 ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoScrollbar)) {
                    ImGui::ImageButton(AIM1.textureId, ImVec2(70.0f, 70.0f));
                    if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                        aimImagePos.x += ImGui::GetIO().MouseDelta.x;
                        aimImagePos.y += ImGui::GetIO().MouseDelta.y;
                    }
                }
                ImGui::End();
                ImGui::PopStyleVar();
                ImGui::PopStyleColor(3);

            }
        }
    }
}

void SaveConfig() {
    std::ofstream file("/storage/emulated/0/Android/data/com.tencent.ig/files/AliPro_Config.txt");
    if (file.is_open()) {
        file << spawn << " " << isEnglish << "\n";
        file << isPlayerLine << " " << isPlayerBox << " " << isSkeleton << " " 
             << isName << " " << isPlayerHealth << " " << isDistance << " " 
             << isNoBot << " " << isVehicles << " " << isLootBox << " "
             << isgraned << " " << isAirDrop << " " << isAirdropPlan << " "
             << isgameinfo << " " << SafeZone << "\n";
        file << Config.XXX << " " << FOVsize << " " << FobDistance << " " 
             << isAimTarget << " " << aimbotmode << " " 
             << isAimNock << " " << isAimIgonreBot << "\n";
        file << isAimbotProOn << " " << ProFOVsize << " " << ProAimDistance << " "
             << ProAimSmooth << " " << ProRecoilComp << " " << ProAimPriority << " "
             << ProAutoBone << "\n";
        file << is120fps << " " << isIpadeView << " " << ipadeViewSize << " " << ALIPROSMALL << "\n";
        file << MySkins.Enabled << " " << MySkins.KillMessage << " "
             << MySkins.M416 << " " << MySkins.AKM << " " << MySkins.SCARL << " "
             << MySkins.M762 << " " << MySkins.DP28 << " " << MySkins.AWM << " "
             << MySkins.UMP45 << " " << MySkins.Vector << " " << MySkins.Tommy << " "
             << MySkins.Bizon << " " << MySkins.P90 << " " << MySkins.M16A4 << " "
             << MySkins.Outfit << " " << MySkins.Vehicle << "\n";
        file << "ITEMS_START\n";
        for (auto& category : items_data) {
            for (auto& item : category["Items"]) {
                int id = item["itemId"].get<int>();
                file << id << " " << Items[id] << "\n";
            }
        }
        file.close();
    }
}

void LoadConfig() {
    std::ifstream file("/storage/emulated/0/Android/data/com.tencent.ig/files/AliPro_Config.txt");
    if (file.is_open()) {
        file >> spawn >> isEnglish;
        file >> isPlayerLine >> isPlayerBox >> isSkeleton 
             >> isName >> isPlayerHealth >> isDistance 
             >> isNoBot >> isVehicles >> isLootBox
             >> isgraned >> isAirDrop >> isAirdropPlan
             >> isgameinfo >> SafeZone;
        file >> Config.XXX >> FOVsize >> FobDistance 
             >> isAimTarget >> aimbotmode 
             >> isAimNock >> isAimIgonreBot;
        file >> isAimbotProOn >> ProFOVsize >> ProAimDistance
             >> ProAimSmooth >> ProRecoilComp >> ProAimPriority
             >> ProAutoBone;
        file >> is120fps >> isIpadeView >> ipadeViewSize >> ALIPROSMALL;
        file >> MySkins.Enabled >> MySkins.KillMessage
             >> MySkins.M416 >> MySkins.AKM >> MySkins.SCARL
             >> MySkins.M762 >> MySkins.DP28 >> MySkins.AWM
             >> MySkins.UMP45 >> MySkins.Vector >> MySkins.Tommy
             >> MySkins.Bizon >> MySkins.P90 >> MySkins.M16A4
             >> MySkins.Outfit >> MySkins.Vehicle;
        std::string marker;
        file >> marker;
        if (marker == "ITEMS_START") {
            int id; bool state;
            while (file >> id >> state) Items[id] = state;
        }
        file.close();
    }
}

void DrawMenu() {
    if (!CROZN_XDD) return;

    ImGui::PushFont(exe_right);
    ImGui::SetNextWindowSize(ImVec2(screenWidth * 0.62f, screenHeight * 0.76f), ImGuiCond_Once);
    ImGui::SetNextWindowPos(ImVec2(screenWidth * 0.19f, screenHeight * 0.12f), ImGuiCond_Once);

    if (ImGui::Begin("Contra Hax 4.6", &CROZN_XDD, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus)) {
    
        static char keyBuf[64] = {};
        static bool loggedIn  = false;
        static bool loggingIn = false;
        static std::string loginErr;

        if (!loggedIn) {
            ImGui::Spacing();
            ImGui::Text(isEnglish ? "Please enter your key below:" : "请输入您的卡密:");
            ImGui::PushItemWidth(-1);
            ImGui::InputText("##key", keyBuf, sizeof(keyBuf));
            ImGui::PopItemWidth();

            if (ImGui::Button(isEnglish ? "PASTE KEY" : "粘贴卡密", ImVec2(ImGui::GetContentRegionAvailWidth(), 45))) {
                auto clip = getClipboardText();
                strncpy(keyBuf, clip.c_str(), sizeof(keyBuf) - 1);
            }
            const char* loginLabel = loggingIn ? (isEnglish ? "Please wait..." : "请稍候...") : (isEnglish ? "Login" : "登录");
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.36f, 1.00f, 1.00f));
            if (ImGui::Button(loginLabel, ImVec2(ImGui::GetContentRegionAvailWidth(), 45))) {
                if (!loggingIn) {
                    loggingIn = true;
                    std::thread([&]() {
                        loginErr = Login(keyBuf);
                        if (loginErr == "OK") loggedIn = bValid && g_Auth == g_Token;
                        loggingIn = false;
                    }).detach();
                }
            }
            ImGui::PopStyleColor();
            if (!loginErr.empty() && loginErr != "OK")
                ImGui::Text(isEnglish ? "Error: %s" : "错误: %s", loginErr.c_str());

            ImGui::Separator();
            ImGui::Text(isEnglish ? "[+] Join Channel For Free Key" : "[+] 加入频道获取免费卡密");
            ImGui::Text(isEnglish ? "[+] Developer : t.me/@uncodekernel" : "[+] 开发者 : t.me/@uncodekernel");
            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
            if (ImGui::Button(isEnglish ? "Join Telegram" : "加入 Telegram", ImVec2(ImGui::GetContentRegionAvailWidth(), 40)))
                OpenURL(OBFUSCATE("https://t.me/SPARK_XT"));
        } else if (CROZN_XDD) {
            
         
// --- CONTRA HAX 4.6 MODERN HEADER ---

ImDrawList* drawList = ImGui::GetWindowDrawList();
ImVec2 winPos = ImGui::GetWindowPos();
ImVec2 winSize = ImGui::GetWindowSize();

// Clean blue outer border
drawList->AddRect(
    winPos,
    ImVec2(winPos.x + winSize.x, winPos.y + winSize.y),
    IM_COL32(45, 115, 255, 230),
    14.0f,
    0,
    2.0f
);

// Subtle inner border
drawList->AddRect(
    ImVec2(winPos.x + 2, winPos.y + 2),
    ImVec2(winPos.x + winSize.x - 2, winPos.y + winSize.y - 2),
    IM_COL32(90, 140, 255, 65),
    13.0f,
    0,
    1.0f
);

// Center title
ImGui::SetCursorPosY(17.0f);

const char* title = "Contra Hax 4.6";
float titleWidth = ImGui::CalcTextSize(title).x;

ImGui::SetCursorPosX((winSize.x - titleWidth) * 0.5f);
ImGui::TextColored(
    ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
    "%s", title
);

// Modern close button
ImGui::SetCursorPos(ImVec2(winSize.x - 53.0f, 9.0f));

ImVec2 closePos = ImGui::GetCursorScreenPos();

ImGui::InvisibleButton("##ModernClose", ImVec2(40, 40));

bool closeHovered = ImGui::IsItemHovered();
bool closeClicked = ImGui::IsItemClicked();

ImU32 closeBg = closeHovered
    ? IM_COL32(220, 45, 55, 255)
    : IM_COL32(55, 65, 85, 230);

drawList->AddRectFilled(
    closePos,
    ImVec2(closePos.x + 40, closePos.y + 40),
    closeBg,
    10.0f
);

drawList->AddRect(
    closePos,
    ImVec2(closePos.x + 40, closePos.y + 40),
    IM_COL32(120, 140, 175, 180),
    10.0f,
    0,
    1.2f
);

// Draw X icon
float cx = closePos.x + 20.0f;
float cy = closePos.y + 20.0f;

drawList->AddLine(
    ImVec2(cx - 6, cy - 6),
    ImVec2(cx + 6, cy + 6),
    IM_COL32(255, 255, 255, 255),
    2.5f
);

drawList->AddLine(
    ImVec2(cx + 6, cy - 6),
    ImVec2(cx - 6, cy + 6),
    IM_COL32(255, 255, 255, 255),
    2.5f
);

if (closeClicked) {
    CROZN_XDD = false;
}

// Header separator line
drawList->AddLine(
    ImVec2(winPos.x + 12, winPos.y + 55),
    ImVec2(winPos.x + winSize.x - 12, winPos.y + 55),
    IM_COL32(75, 110, 170, 130),
    1.2f
);

ImGui::SetCursorPosY(65.0f);

// Sidebar

            ImGui::BeginChild("##sidebar", ImVec2(175, 0), false);
            {
                ImGui::Spacing();
                DrawPillTab(ICON_FA_HOME, isEnglish ? "Main" : "主要", 91, basic);
                ImGui::Dummy(ImVec2(0, 5));
                DrawPillTab(ICON_FA_DESKTOP, isEnglish ? "Esp" : "透视", 1, basic);
                ImGui::Dummy(ImVec2(0, 5));
                DrawPillTab(ICON_FA_CROSSHAIRS, isEnglish ? "Aimbot" : "自瞄", 2, basic);
                ImGui::Dummy(ImVec2(0, 5));
                DrawPillTab(ICON_FA_HAND_PEACE, isEnglish ? "Item" : "物品", 3, basic);
                ImGui::Dummy(ImVec2(0, 5));
                DrawPillTab(ICON_FA_COG, isEnglish ? "SDK" : "功能", 4, basic);
                ImGui::Dummy(ImVec2(0, 5));
                DrawPillTab(ICON_FA_CAR, isEnglish ? "Skins" : "皮肤", 5, basic);
            }
            ImGui::EndChild();
            ImGui::SameLine();

            // Content
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14.0f);
            ImGui::BeginChild("##content", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
            ImGui::PopStyleVar();
            {
                switch (Settings::Tab) {
                case 91:
                    if (ImGui::Button(isEnglish ? "SAVE SETTINGS" : "保存设置", ImVec2(-1, 45))) SaveConfig(); 
                    ImGui::Spacing();
                    if (ImGui::Button(isEnglish ? "LOAD SETTINGS" : "加载设置", ImVec2(-1, 45))) LoadConfig();
                    ImGui::Separator();
                    ImGui::BulletText(isEnglish ? "License: %s" : "授权: %s", EXP.c_str());
                    ImGui::BulletText("Contra Hax 4.6 (Secure Core)");
                    ImGui::Separator();
                    ImGui::BulletText(isEnglish ? "[+] Bypass Updated" : "[+] 防封已更新");
                    ImGui::BulletText(isEnglish ? "[+] Kill Limit : 40" : "[+] 击杀限制 : 40");
                    ImGui::BulletText(isEnglish ? "[+] Play safe | Avoid Reports" : "[+] 安全游戏 | 避免举报");
                    ImGui::Separator();
                    if (ImGui::RadioButton("English", isEnglish))  isEnglish = true;
                    ImGui::SameLine();
                    if (ImGui::RadioButton("Chinese", !isEnglish)) isEnglish = false;
                    break;
                case 1:
                    if (ImGui::BeginTable("esp_t", 2)) {
                        struct E { const char* n; bool* v; };
                        const E es[] = {
                            {isEnglish ? "Line" : "射线", &isPlayerLine},
                            {isEnglish ? "Box" : "方框", &isPlayerBox},
                            {isEnglish ? "Skeleton" : "骨骼", &isSkeleton},
                            {isEnglish ? "Name" : "名字", &isName},
                            {isEnglish ? "Health" : "血量", &isPlayerHealth},
                            {isEnglish ? "Distance" : "距离", &isDistance},
                            {isEnglish ? "Team ID" : "队伍编号", &isTeamId},
                            {isEnglish ? "No Bot" : "屏蔽人机", &isNoBot},
                            {isEnglish ? "Vehicle" : "载具", &isVehicles},
                            {isEnglish ? "LootBox" : "物资盒", &isLootBox},
                            {isEnglish ? "GN Warn" : "手雷预警", &isgraned},
                            {isEnglish ? "AirDrop" : "空投", &isAirDrop},
                            {isEnglish ? "AirPlane" : "飞机", &isAirdropPlan},
                            {isEnglish ? "Game Info" : "游戏信息", &isgameinfo},
                            {isEnglish ? "Red Zone" : "轰炸区", &SafeZone},
                        };
                        for (const auto& e : es) { ImGui::TableNextColumn(); CustomCheckbox(e.n, e.v); }
                        ImGui::EndTable();
                    }
                    break;
                case 2:
                {
                    if (ImGui::CollapsingHeader(isEnglish ? "Standard Aimbot (V1)" : "标准自瞄 (V1)")) {
                        CustomCheckbox(isEnglish ? "Enable Aimbot" : "启用自瞄", &Config.XXX);
                        ImGui::Spacing();
                        ImGui::SliderFloat(isEnglish ? "Fov Size" : "视野大小", &FOVsize, 0.0f, 250.0f);
                        ImGui::SliderFloat(isEnglish ? "Aim Distance" : "瞄准距离", &FobDistance, 0.0f, 200.0f, "%.0f");
                        ImGui::Spacing();
                        isAimRecoil = true; isRecc = 0.900f;
                        const char* targetOptions[] = { isEnglish ? "Head" : "头", isEnglish ? "Body" : "身体" };
                        ImGui::Combo(isEnglish ? "##Target" : "##目标", (int*)&isAimTarget, targetOptions, IM_ARRAYSIZE(targetOptions));
                        const char* triggerModes[] = { isEnglish ? "Shooting" : "射击", isEnglish ? "Scoping" : "开镜", isEnglish ? "Both" : "两者", isEnglish ? "ANY" : "任意" };
                        ImGui::Combo(isEnglish ? "##Trigger" : "##触发模式", (int*)&aimbotmode, triggerModes, IM_ARRAYSIZE(triggerModes));
                        ImGui::Spacing();
                    } 
                    ImGui::Separator();
                    if (ImGui::CollapsingHeader(isEnglish ? "Pro Aimbot (V2 - Smooth & Predict)" : "高级自瞄 (V2 - 平滑和预判)")) {
                        CustomCheckbox(isEnglish ? "Enable V2 (Pro)" : "启用 V2 (高级)", &isAimbotProOn);
                        if (isAimbotProOn) isAimbotOn = false; 
                        ImGui::SliderFloat(isEnglish ? "Pro FOV Size" : "视野大小", &ProFOVsize, 0.f, 300.f, "%.0f");
                        ImGui::SliderFloat(isEnglish ? "Pro Aim Distance" : "瞄准距离", &ProAimDistance, 0.f, 400.f, "%.0f M");
                        ImGui::SliderFloat(isEnglish ? "Aim Smoothness" : "平滑度", &ProAimSmooth, 1.0f, 10.0f, "%.1f");
                        ImGui::SliderFloat(isEnglish ? "Recoil Comp" : "后坐力补偿", &ProRecoilComp, 0.0f, 5.0f, "%.1f");
                        const char* pList[] = { isEnglish ? "Distance Based" : "距离优先", isEnglish ? "FOV Based (Crosshair)" : "准星优先" };
                        ImGui::Combo(isEnglish ? "Priority" : "优先目标", &ProAimPriority, pList, 2);
                        CustomCheckbox(isEnglish ? "Auto-Bone (Visible Target)" : "自动瞄准骨骼 (仅可见目标)", &ProAutoBone);
                    } 
                    ImGui::Separator();
                    ImGui::TextColored(ImVec4(1, 1, 0, 1), isEnglish ? "Shared Settings" : "通用设置");
                    const char* triggerModesGlobal[] = { isEnglish ? "Shooting" : "射击", isEnglish ? "Scoping" : "开镜", isEnglish ? "Both" : "两者", isEnglish ? "ANY" : "任意" };
                    ImGui::Combo(isEnglish ? "Trigger Button" : "触发模式", &aimbotmode, triggerModesGlobal, 4);
                    CustomCheckbox(isEnglish ? "Ignore Knocked" : "忽略倒地", &isAimNock);
                    ImGui::SameLine();
                    CustomCheckbox(isEnglish ? "Ignore Bots" : "忽略机器人", &isAimIgonreBot);
                    break; 
                }
                case 3:
                    for (auto& category : items_data) {
                        if (ImGui::CollapsingHeader(category["Category"].get<std::string>().c_str())) {
                            if (ImGui::BeginTable("items_t", 3)) {
                                for (auto& item : category["Items"]) {
                                    ImGui::TableNextColumn();
                                    CustomCheckbox(item["itemName"].get<std::string>().c_str(), reinterpret_cast<bool*>(&Items[item["itemId"].get<int>()]));
                                }
                                ImGui::EndTable();
                            }
                        }
                    }
                    break;
                case 4:
                    CustomCheckbox(isEnglish ? "120fps" : "120帧", &is120fps);
                    CustomCheckbox(isEnglish ? "Wide View" : "广角视野 (iPad)", &isIpadeView);
                    ImGui::SliderFloat(isEnglish ? "FOV" : "视野调整", &ipadeViewSize, 90.f, 120.f);
                    CustomCheckbox(isEnglish ? "Small Crosshair" : "小准星", &ALIPROSMALL);
                    break;
                case 5:
                {
                    ImGui::TextColored(ImVec4(0, 1, 0, 1), isEnglish ? "SKIN MODE" : "皮肤模式");
                    CustomCheckbox(isEnglish ? "Enable Skin Hack" : "启用皮肤修改", &MySkins.Enabled);
                    ImGui::SameLine();
                    CustomCheckbox(isEnglish ? "Kill Message" : "击杀播报", &MySkins.KillMessage); 
                    ImGui::Separator();
                    if (ImGui::TreeNode(isEnglish ? "Weapon Skins" : "武器皮肤")) {
                        if (ImGui::Button(isEnglish ? "M416 Glacier" : "M416 冰霜核心"))  MySkins.M416 = 1101004046;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "M416 The Fool" : "M416 愚人小丑")) MySkins.M416 = 1101004062;
                        if (ImGui::Button(isEnglish ? "AKM Glacier" : "AKM 冰霜核心"))   MySkins.AKM = 1101001002;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "AKM Seven Seas" : "AKM 七海")) MySkins.AKM = 1101001213;
                        if (ImGui::Button(isEnglish ? "M416 Immolation" : "M416 狱火")) MySkins.M416 = 1101004236;
                        if (ImGui::Button(isEnglish ? "SCAR-L Lab" : "SCAR-L 升级工坊"))    MySkins.SCARL = 1101003146;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "M762 Lab" : "M762 升级工坊"))      MySkins.M762 = 1101008103;
                        if (ImGui::Button(isEnglish ? "DP-28 Lab" : "DP-28 升级工坊"))     MySkins.DP28 = 1105002035;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "AWM Lab" : "AWM 升级工坊"))       MySkins.AWM = 1103003051;
                        if (ImGui::Button(isEnglish ? "UMP45 Lab" : "UMP45 升级工坊"))     MySkins.UMP45 = 1102002090;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Vector Lab" : "Vector 升级工坊"))    MySkins.Vector = 1102003090;
                        if (ImGui::Button(isEnglish ? "Thompson Lab" : "汤姆逊 升级工坊"))  MySkins.Tommy = 1102004048;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Bizon Lab" : "野牛 升级工坊"))     MySkins.Bizon = 1102005007;
                        if (ImGui::Button(isEnglish ? "P90 Lab" : "P90 升级工坊"))       MySkins.P90 = 1102105012;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "M16A4 Lab" : "M16A4 升级工坊"))     MySkins.M16A4 = 1101002117;
                        ImGui::TreePop();
                    }
                    if (ImGui::TreeNode(isEnglish ? "Premium Outfits" : "高级套装")) {
                        if (ImGui::Button(isEnglish ? "Golden Pharaoh" : "金色法老")) MySkins.Outfit = 1405628;
                        if (ImGui::Button(isEnglish ? "Mummy Set" : "木乃伊套装"))      MySkins.Outfit = 1400687;
                        if (ImGui::Button(isEnglish ? "Galadria X-Suit" : "Galadria X服")) MySkins.Outfit = 1407366;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Marmoris X-Suit" : "Marmoris X服")) MySkins.Outfit = 1407441;
                        if (ImGui::Button(isEnglish ? "Arcane Jester" : "秘法小丑"))   MySkins.Outfit = 1407512;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Poseidon X-Suit" : "海神 X服")) MySkins.Outfit = 1405983;
                        if (ImGui::Button(isEnglish ? "Ignis X-Suit" : "狱火 X服"))    MySkins.Outfit = 1406469;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Silvanus X-Suit" : "森林 X服")) MySkins.Outfit = 1407142;
                        ImGui::TreePop();
                    }
                    if (ImGui::TreeNode(isEnglish ? "Vehicles" : "载具皮肤")) {
                        if (ImGui::Button(isEnglish ? "UAZ Upgrade" : "乌阿斯 升级"))   MySkins.Vehicle = 2301072;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Dacia Special" : "达西亚 特别版")) MySkins.Vehicle = 1903074;
                        if (ImGui::Button(isEnglish ? "Coupe RB" : "轿跑 RB"))      MySkins.Vehicle = 1961025;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Buggy Upgrade" : "蹦蹦 升级")) MySkins.Vehicle = 1907059;
                        if (ImGui::Button(isEnglish ? "Mirado" : "跑车 Mirado"))        MySkins.Vehicle = 1915008;
                        ImGui::SameLine();
                        if (ImGui::Button(isEnglish ? "Monster Truck" : "大脚车")) MySkins.Vehicle = 1953008;
                        ImGui::TreePop();
                    }
                    if (ImGui::Button(isEnglish ? "RESET ALL SKINS" : "重置所有皮肤", ImVec2(-1, 40))) {
                        MySkins.M416 = 0; MySkins.AKM = 0; MySkins.Outfit = 0;
                        MySkins.SCARL = 0; MySkins.M762 = 0; MySkins.DP28 = 0; 
                        MySkins.AWM = 0; MySkins.UMP45 = 0; MySkins.Tommy = 0; 
                        MySkins.Vector = 0; MySkins.Bizon = 0; MySkins.P90 = 0; 
                        MySkins.M16A4 = 0; MySkins.Vehicle = 0;
                    }
                }
                break;
                } 
            }
            ImGui::EndChild();
        }
    }
    ImGui::End();
    ImGui::PopFont();
}

void InitImGui() {
    InitTexture();

    ImGui::CreateContext();

	
	
	
	
    ImGuiStyle& st = ImGui::GetStyle();
    st.GrabRounding = st.WindowRounding = st.FrameRounding = st.TabRounding = st.ScrollbarRounding = 4.f;
   st.WindowRounding = 14.0f;
st.ChildRounding = 10.0f;
st.FrameRounding = 6.0f;
st.GrabRounding = 6.0f;
st.TabRounding = 8.0f;
st.ScrollbarRounding = 8.0f;
    auto& c = st.Colors;
    c[ImGuiCol_Text]          = ImColor(255,255,255,255);
    c[ImGuiCol_WindowBg]      = ImColor(37, 45, 56, 240);
    c[ImGuiCol_FrameBg]       = ImColor(51, 64, 73, 150);
    c[ImGuiCol_TitleBg]       = c[ImGuiCol_TitleBgActive] = ImColor(26, 38, 42, 255);
    c[ImGuiCol_Button]        = ImColor(31, 30, 31, 255);
    c[ImGuiCol_ButtonActive]  = c[ImGuiCol_ButtonHovered] = ImColor(39,172,57,255);
    c[ImGuiCol_CheckMark]     = ImVec4(0.39f,1.72f,0.57f,1.f);
    c[ImGuiCol_Separator]     = ImColor(70,70,70,255);

    ImGui::GetStyle().ScaleAllSizes(2.0f);
    st.ScrollbarSize = 8.0f; // slimmer scrollbar
    ImGui_ImplAndroid_Init();
    ImGui_ImplOpenGL3_Init("#version 300 es");

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;

    static const ImWchar kTextRanges[] = {0x0020,0x00FF, 0x2010,0x205E, 0x0600,0x06FF, 0xFE00,0xFEFF, 0};
    static const ImWchar kIconRanges[] = {0xF000,0xF3FF, 0};

    ImFontConfig baseCfg; baseCfg.FontDataOwnedByAtlas = false;
    ImFontConfig iconCfg; iconCfg.MergeMode = true; iconCfg.PixelSnapH = true;

    exe_right = io.Fonts->AddFontFromMemoryTTF(
        const_cast<void*>(reinterpret_cast<const void*>(NIKE_data)),
        NIKE_size, 24.f, &baseCfg, io.Fonts->GetGlyphRangesChineseFull());
    io.Fonts->AddFontFromMemoryCompressedTTF(
        font_awesome_data, font_awesome_size, 22.f, &iconCfg, kIconRanges);
}

EGLBoolean (*orig_eglSwapBuffers)(EGLDisplay, EGLSurface);
EGLBoolean _eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH,  &screenWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &screenHeight);
    if (screenWidth <= 0 || screenHeight <= 0)
        return orig_eglSwapBuffers(dpy, surface);
    if (!g_App)
        return orig_eglSwapBuffers(dpy, surface);
    if (g_App->window)  screenWidth1  = ANativeWindow_getWidth(g_App->window);
    if (g_App->window)  screenHeight1 = ANativeWindow_getHeight(g_App->window);
    if (g_App->config)  density = static_cast<float>(AConfiguration_getDensity(g_App->config));

    if (!initImGui) {
        InitImGui();
        initImGui = true;
    }

    glViewport(0, 0, screenWidth, screenHeight);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(screenWidth, screenHeight);
    ImGui::NewFrame();

    DrawESP(ImGui::GetBackgroundDrawList());
    DrawMenu();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return orig_eglSwapBuffers(dpy, surface);
}

int (*original_AInputQueue_getEvent)(AInputQueue*, AInputEvent**);
int hooked_AInputQueue_getEvent(AInputQueue* queue, AInputEvent** event) {
    int result = original_AInputQueue_getEvent(queue, event);
    if (result < 0 || !*event) return result;
    if (AInputEvent_getType(*event) != AINPUT_EVENT_TYPE_MOTION) return result;

    int32_t action = AMotionEvent_getAction(*event) & AMOTION_EVENT_ACTION_MASK;
    int32_t idx = 0;
    if (action == AMOTION_EVENT_ACTION_POINTER_DOWN ||
        action == AMOTION_EVENT_ACTION_POINTER_UP) {
        idx = (AMotionEvent_getAction(*event) & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)
              >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
    }

    float rawX = AMotionEvent_getX(*event, idx);
    float rawY = AMotionEvent_getY(*event, idx);
    float sX   = (screenWidth1  > 0) ? (rawX * screenWidth)  / screenWidth1  : rawX;
    float sY   = (screenHeight1 > 0) ? (rawY * screenHeight) / screenHeight1 : rawY;

    ImGuiIO& io = ImGui::GetIO();
    switch (action) {
        case AMOTION_EVENT_ACTION_DOWN:
        case AMOTION_EVENT_ACTION_POINTER_DOWN:
            io.MousePos = ImVec2(sX, sY); io.MouseDown[0] = true;  break;
        case AMOTION_EVENT_ACTION_UP:
        case AMOTION_EVENT_ACTION_POINTER_UP:
            io.MousePos = ImVec2(sX, sY); io.MouseDown[0] = false; break;
        case AMOTION_EVENT_ACTION_MOVE:
            io.MousePos = ImVec2(sX, sY); break;
        default: break;
    }
    return result;
}

void *main_thread(void *) {
    UE4 = Tools::GetBaseAddress("libUE4.so");
    while (!UE4) {
        UE4 = Tools::GetBaseAddress("libUE4.so");
        sleep(1);
    }
        
    GNames_Offset = 0x8be1bfc;
    GUObject_Offset = 0xf360880;
    GetActorArray = 0xa98c458;
    GEngine_Offset = 0xf621d90;
    GNativeAndroidApp_Offset = 0xf08f3a8;
    RenderOffset = 0x55E0C08;
    Actors_Offset = 0xA0;
		
    shadowhook_init(shadowhook_mode_t::SHADOWHOOK_MODE_UNIQUE, (void*)0);
    shadowhook_hook_sym_name("libandroid.so", "AInputQueue_getEvent", (void*)hooked_AInputQueue_getEvent, (void**)&original_AInputQueue_getEvent);
    shadowhook_hook_sym_name("libEGL.so", "eglSwapBuffers", (void *)_eglSwapBuffers, (void **)&orig_eglSwapBuffers);

    while (!g_App) {
        g_App = *(android_app **) (UE4 + GNativeAndroidApp_Offset);
        sleep(1);
    }

    FName::GNames = GetGNames();
    while (!FName::GNames) {
        FName::GNames = GetGNames();
        sleep(1);
    }
    UObject::GUObjectArray = (FUObjectArray *) (UE4 + GUObject_Offset);
    
    pthread_t t;
    items_data = json::parse(ITEMS);
    return nullptr;
}

__attribute__((constructor)) void _init() {
    pthread_t t;
    pthread_create(&t, NULL, main_thread, NULL);
}


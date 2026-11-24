#include "AboutTheProgramState.h"

extern const char* GOBACK_TEXTURE_PATH;
extern const char* GITHUB_LINK;

static void Update(AboutTheProgramState* aboutTheProgramState, ProgramState* currentProgramState);
static void Draw(AboutTheProgramState *aboutTheProgramState);
static void UseColorTheme(AboutTheProgramState* aboutTheProgramState, ColorTheme* colorTheme);

void InitAboutTheProgramState(AboutTheProgramState* aboutTheProgramState, LanguageTable* languageTable, Settings* settings, ColorTheme* colorTheme, Font* font, char* errorMessage) {
    //  TODO:
    //
    aboutTheProgramState->languageTable = languageTable;
    aboutTheProgramState->settings = settings;
    aboutTheProgramState->font = font;
    aboutTheProgramState->errorMessageDest = errorMessage;
    aboutTheProgramState->colorTheme = colorTheme;

    aboutTheProgramState->goBackTxtr = LoadTexture(GOBACK_TEXTURE_PATH);
    UseColorTheme(aboutTheProgramState, colorTheme);

    //  title
    InitTextFieldLocalized(&aboutTheProgramState->calendarTitle, font, GetLanguageUnit(languageTable, "Calendar"));
    SetDimensionsForTextField(&aboutTheProgramState->calendarTitle.setts, (Vector2){960, 25}, 130, TEXT_TOP);
    aboutTheProgramState->calendarTitle.setts.color = aboutTheProgramState->titleClr;
    //  Go Back Button
    Button* bttn = &aboutTheProgramState->goBackButton.button;
    InitTextureButton(&aboutTheProgramState->goBackButton, (Vector2){1846, 20}, bttn->normal, bttn->highlighted, bttn->pressed, &aboutTheProgramState->goBackTxtr);
    //  author section text
    InitTextFieldLocalized(&aboutTheProgramState->authorSection, font, GetLanguageUnit(languageTable, "Author"));
    SetDimensionsForTextField(&aboutTheProgramState->authorSection.setts, (Vector2){150, 250}, 50, TEXT_LEFT);
    aboutTheProgramState->authorSection.setts.color = aboutTheProgramState->aboutSectionClr;
    //  author text - data
    InitTextField(&aboutTheProgramState->authorData, font, "Kacper Małecki");
    SetDimensionsForTextField(&aboutTheProgramState->authorData.setts, (Vector2){825, 250}, 50, TEXT_LEFT);
    aboutTheProgramState->authorData.setts.color = aboutTheProgramState->aboutDataClr;
    //  release date section
    InitTextFieldLocalized(&aboutTheProgramState->releaseDateSection, font, GetLanguageUnit(languageTable, "ReleaseDate"));
    SetDimensionsForTextField(&aboutTheProgramState->releaseDateSection.setts, (Vector2){150, 380}, 50, TEXT_LEFT);
    aboutTheProgramState->releaseDateSection.setts.color = aboutTheProgramState->aboutSectionClr;
    //  release date text - data
    InitTextField(&aboutTheProgramState->releaseDateData, font, "??.12.2026");
    SetDimensionsForTextField(&aboutTheProgramState->releaseDateData.setts, (Vector2){825, 380}, 50, TEXT_LEFT);
    aboutTheProgramState->releaseDateData.setts.color = aboutTheProgramState->aboutDataClr;
    //  programming language section
    InitTextFieldLocalized(&aboutTheProgramState->programmingLangSection, font, GetLanguageUnit(languageTable, "ProgrammingLang"));
    SetDimensionsForTextField(&aboutTheProgramState->programmingLangSection.setts, (Vector2){150, 510}, 50, TEXT_LEFT);
    aboutTheProgramState->programmingLangSection.setts.color = aboutTheProgramState->aboutSectionClr;
    //  programming language text - data
    InitTextField(&aboutTheProgramState->programmingLangData, font, "C");
    SetDimensionsForTextField(&aboutTheProgramState->programmingLangData.setts, (Vector2){825, 510}, 50, TEXT_LEFT);
    aboutTheProgramState->programmingLangData.setts.color = aboutTheProgramState->aboutDataClr;
    //  github section
    InitTextFieldLocalized(&aboutTheProgramState->githubSection, font, GetLanguageUnit(languageTable, "GitHubLink"));
    SetDimensionsForTextField(&aboutTheProgramState->githubSection.setts, (Vector2){150, 640}, 50, TEXT_LEFT);
    aboutTheProgramState->githubSection.setts.color = aboutTheProgramState->aboutSectionClr;
    //  github button
    bttn = &aboutTheProgramState->githubLinkButton.button;
    InitTextFieldButton(&aboutTheProgramState->githubLinkButton, font, GITHUB_LINK, 50, (Rectangle){800, 590, 1100, 90}, bttn->normal, bttn->highlighted, bttn->pressed);
    //aboutTheProgramState->programmingLangData.setts.color = aboutTheProgramState->aboutSectionClr;    //  TODO: ???????
    aboutTheProgramState->githubLinkButton.textField.setts.color = aboutTheProgramState->hyperlinkClr;
    //  raylib section
    InitTextFieldLocalized(&aboutTheProgramState->raylibInfo, font, GetLanguageUnit(languageTable, "RaylibInfo"));
    SetDimensionsForTextField(&aboutTheProgramState->raylibInfo.setts, (Vector2){150, 770}, 50, TEXT_LEFT);
    aboutTheProgramState->raylibInfo.setts.color = aboutTheProgramState->aboutSectionClr;
    //  Collegium Witelona section
    InitTextFieldLocalized(&aboutTheProgramState->collegiumWitelonaInfo, font, GetLanguageUnit(languageTable, "CollegiumWitelonaInfo"));
    SetDimensionsForTextField(&aboutTheProgramState->collegiumWitelonaInfo.setts, (Vector2){150, 900}, 50, TEXT_LEFT);
    aboutTheProgramState->collegiumWitelonaInfo.setts.color = aboutTheProgramState->aboutSectionClr;

    //  TODO: finish this function, so the program can run properly with a crash!!!!!!!!!!!!!
}
void RunAboutTheProgramState(AboutTheProgramState* aboutTheProgramState, ProgramState* currentProgramState) {
    while (*currentProgramState == STATE_ABOUT_THE_PROGRAM && !WindowShouldClose()) {
        // Update
        Update(aboutTheProgramState, currentProgramState);
        // Draw
        OnBeginDrawing();
        Draw(aboutTheProgramState);
        OnEndDrawing();
    }

    if (WindowShouldClose() && *currentProgramState != STATE_FATAL_ERROR) {
        *currentProgramState = STATE_CLOSE_THE_PROGRAM;
    }
}

void UnloadAboutTheProgramState(AboutTheProgramState* aboutTheProgramState) {
    UnloadTexture(aboutTheProgramState->goBackTxtr);
}

static void Update(AboutTheProgramState* aboutTheProgramState, ProgramState* currentProgramState) {
    //  TODO:
    //
    //  scaling mouse position
    Vector2 mousePosScaled;
    ScaleMousePosition(&mousePosScaled);
    //  Events / Input
    if (IsKeyReleased(KEY_SPACE)) {
        ToggleFullscreen();
        if (!IsWindowFullscreen()) {
            MaximizeWindow();
        }
    }
    //  UPDATE
    //  go back button
    UpdateButton(&aboutTheProgramState->goBackButton.button, mousePosScaled);
    if (WasButtonPressed(&aboutTheProgramState->goBackButton.button)) {
        *currentProgramState = STATE_SETTINGS;
    }
    //  github link button
    UpdateButton(&aboutTheProgramState->githubLinkButton.button, mousePosScaled);
    if (WasButtonPressed(&aboutTheProgramState->githubLinkButton.button)) {
        OpenURL(GITHUB_LINK);
    }
}

static void Draw(AboutTheProgramState *aboutTheProgramState) {
    ClearBackground(aboutTheProgramState->backgroundColor);                     //  background
    DrawTextFieldLocalized(&aboutTheProgramState->calendarTitle);               //  title text
    DrawTextureButton(&aboutTheProgramState->goBackButton);                     //  back button
    DrawTextFieldLocalized(&aboutTheProgramState->authorSection);               //  author section text
    DrawTextField(&aboutTheProgramState->authorData);                           //  author data text
    DrawTextFieldLocalized(&aboutTheProgramState->releaseDateSection);          //  release date section text
    DrawTextField(&aboutTheProgramState->releaseDateData);                      //  release date data text
    DrawTextFieldLocalized(&aboutTheProgramState->programmingLangSection);      //  programming lang section text
    DrawTextField(&aboutTheProgramState->programmingLangData);                  //  programming lang data text
    DrawTextFieldLocalized(&aboutTheProgramState->githubSection);               //  github section text
    DrawTextFieldButton(&aboutTheProgramState->githubLinkButton);               //  github link button
    DrawTextFieldLocalized(&aboutTheProgramState->raylibInfo);                  //  raylib section text
    DrawTextFieldLocalized(&aboutTheProgramState->collegiumWitelonaInfo);       //  collegium witelona section text
}

static void UseColorTheme(AboutTheProgramState* aboutTheProgramState, ColorTheme* colorTheme) {
    //  about background
    ButtonTheme* bttnTheme = GetButtonTheme(colorTheme, "GoBackButton");
    SingleTheme* snglTheme = GetSingleTheme(colorTheme, "SettingsBackground");
    aboutTheProgramState->backgroundColor = snglTheme->clr;
    //  go back button
    aboutTheProgramState->goBackButton.button.normal = bttnTheme->normal;
    aboutTheProgramState->goBackButton.button.highlighted = bttnTheme->highlight;
    aboutTheProgramState->goBackButton.button.pressed = bttnTheme->pressed;
    //  title text
    snglTheme = GetSingleTheme(colorTheme, "TitleText");
    aboutTheProgramState->titleClr = snglTheme->clr;
    //  section text
    snglTheme = GetSingleTheme(colorTheme, "SettingsSectionText");
    aboutTheProgramState->aboutSectionClr = snglTheme->clr;
    //  section data text
    snglTheme = GetSingleTheme(colorTheme, "SectionDataText");
    aboutTheProgramState->aboutDataClr = snglTheme->clr;
    //  hyperlink button and text
    bttnTheme = GetButtonTheme(colorTheme, "DefaultButton");
    aboutTheProgramState->githubLinkButton.button.normal = bttnTheme->normal;
    aboutTheProgramState->githubLinkButton.button.highlighted = bttnTheme->highlight;
    aboutTheProgramState->githubLinkButton.button.pressed = bttnTheme->pressed;
    snglTheme = GetSingleTheme(colorTheme, "HyperlinkText");
    aboutTheProgramState->hyperlinkClr = snglTheme->clr;
}
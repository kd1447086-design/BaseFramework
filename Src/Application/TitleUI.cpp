#include "main.h"
#include "TitleUI.h"

// 初期化
void TitleUI::Init()
{
    m_selectIndex = 0;
    m_isDecisionRequested = false;
    m_prevMousePos = { 0, 0 };


    m_prevUp = false;
    m_prevDown = false;
    m_prevF = false;

    m_mousePos = { 0, 0 };
    m_mouseClick = false;
    m_prevMouseClick = false;
    m_isMouseOnMenu = false;


    // タイトル背景画像を読み込む
    m_backgroundTex.Load("Texture/Title.png");

    m_ignoreInput = true;

}
// 更新
void TitleUI::Update()
{
    //タイトルに戻った直後の入力を無視
    if (m_ignoreInput)
    {
        if (!(GetAsyncKeyState('F') & 0x8000) && !(GetAsyncKeyState('W') & 0x8000) && !(GetAsyncKeyState('S') & 0x8000) && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
        {
            m_ignoreInput = false;
        }

        return;
    }

    // キーの状態を取得
    bool upNow = (GetAsyncKeyState('W') & 0x8000) != 0;
    bool downNow = (GetAsyncKeyState('S') & 0x8000) != 0;
    bool fNow = (GetAsyncKeyState('F') & 0x8000) != 0;

    // マウスの画面座標を取得
    GetCursorPos(&m_mousePos);

    // 画面座標をウィンドウ内の座標に変換
    ScreenToClient(
        APP.m_window.GetWndHandle(),
        &m_mousePos
    );

    // マウスのクリック状態を取得
    m_mouseClick = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;

    // マウス座標を画面中央基準に変換
    int mouseX = m_mousePos.x - 640;
    int mouseY = 360 - m_mousePos.y;
    // マウスが動いたか確認
    bool mouseMoved =
        (m_mousePos.x != m_prevMousePos.x ||
            m_mousePos.y != m_prevMousePos.y);


    // マウスがメニュー項目の上にあるか確認
    m_isMouseOnMenu = false;

    for (int i = 0; i < m_menuCount; i++)
    {
        int posY = 20 - i * 70;

        if (mouseX >= -220 && mouseX <= 100 &&
            mouseY >= posY - 25 && mouseY <= posY + 25)
        {
            m_isMouseOnMenu = true;

            // マウスが動いたときだけ選択を変更
            if (mouseMoved && !upNow && !downNow)
            {
                m_selectIndex = i;
            }

            break;
        }
    }





    // 上キー
    if (upNow && !m_prevUp)
    {
        m_selectIndex--;

        if (m_selectIndex < 0)
        {
            m_selectIndex = m_menuCount - 1;
        }
    }

    // 下キー
    if (downNow && !m_prevDown)
    {
        m_selectIndex++;

        if (m_selectIndex >= m_menuCount)
        {
            m_selectIndex = 0;
        }
    }

    // 選択番号が範囲外にならないようにする
    if (m_selectIndex < 0)
    {
        m_selectIndex = 0;
    }

    if (m_selectIndex >= m_menuCount)
    {
        m_selectIndex = m_menuCount - 1;
    }


    // Fキーで決定
    if (fNow && !m_prevF)
    {
        m_isDecisionRequested = true;
    }

    // メニュー項目上で左クリックしたら決定
    if (m_isMouseOnMenu &&
        m_mouseClick && !m_prevMouseClick)
    {
        m_isDecisionRequested = true;
    }

    // キーの状態を保存
    m_prevUp = upNow;
    m_prevDown = downNow;
    m_prevF = fNow;
    // マウスクリック状態を保存
    m_prevMouseClick = m_mouseClick;
    // マウス位置を保存
    m_prevMousePos = m_mousePos;


}
// 描画
void TitleUI::Draw()
{
    // タイトル背景画像を画面全体に表示
    SHADER.m_spriteShader.DrawTex(
        &m_backgroundTex,
        0, 0,
        1280, 720
    );


    // ゲームタイトル
    SHADER.m_spriteShader.DrawString(
        -150, 180,
        "UNTITLED RPG",
        Math::Color(1, 1, 1, 1)
    );

    // メニュー項目
    const char* menuNames[m_menuCount] =
    {
        "NEW GAME",
        "CONTINUE",
        "QUIT"
    };

    for (int i = 0; i < m_menuCount; i++)
    {
        int posY = 20 - i * 70;

        // 選択中の項目に印を付ける
        if (m_selectIndex == i)
        {
            SHADER.m_spriteShader.DrawString(
                -180, posY,
                ">",
                Math::Color(1, 1, 0, 1)
            );
        }

        // メニュー文字
        SHADER.m_spriteShader.DrawString(
            -130, posY,
            menuNames[i],
            Math::Color(1, 1, 1, 1)
        );
    }

    // 操作説明
    SHADER.m_spriteShader.DrawString(
        -450, -250,
        "W / S : Select    F / Mouse Click : Confirm",
        Math::Color(1, 1, 1, 1)
    );
}
// リソースの解放
void TitleUI::Release()
{
    // 背景画像の解放
    m_backgroundTex.Release();



}

/*!
@file Sprite.cpp
@brief スプライト実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {
	//--------------------------------------------------------------------------------------
	//	class InputManager : public GameObject;
	// ボタンの入力を管理するクラス
	//--------------------------------------------------------------------------------------

	bool InputManager::Chack(MenuInput input)const
	{
		auto& device = App::GetApp()->GetInputDevice();

		auto& key = device.GetKeyState();

		auto& pad = device.GetControlerVec()[0];

		switch (input)
		{
		case MenuInput::Up:
			return key.m_bPressedKeyTbl['W'] || (pad.bConnected && (pad.wPressedButtons & XINPUT_GAMEPAD_DPAD_UP));

		case MenuInput::Down:
			return key.m_bPressedKeyTbl['S'] || (pad.bConnected && (pad.wPressedButtons & XINPUT_GAMEPAD_DPAD_DOWN));

		case MenuInput::Decision:
			return key.m_bPressedKeyTbl[VK_SPACE] || (pad.bConnected && (pad.wPressedButtons & XINPUT_GAMEPAD_A));

		}
		
		return false;
	}


	//--------------------------------------------------------------------------------------
	//	class MenuSelector : public GameObject;
	// 　ボタンの表示と選択を管理するクラス
	//--------------------------------------------------------------------------------------

	void MenuSelector::AddButton(
		const wstring& texture,const wstring& evventName, 
		const Vec2& scale, const Vec2& StartPos,const Vec2& position)
	{
		MenuButtion data;

		data.TextureKey = texture;
		data.EventName = evventName;
		data.Scale = scale;
		data.StartPos = StartPos;
		data.Position = position;

		auto ui = GetStage()->AddGameObject<AnimUI>(texture, true, scale, StartPos);
	
		data.UI = ui;

		m_buttons.push_back(data);
	}

	void MenuSelector::OnCreate()
	{
		m_input = GetStage()->AddGameObject<InputManager>();

		m_selectFrame = GetStage()->AddGameObject<StaticUI>
			(L"SelectFrame", true, Vec2(FRAME_SIZE_X, FRAME_SIZE_Y), Vec2(0.0f, 0.0f));

		//UpdateSelection();
	}

	void MenuSelector::InitializeMenu()
	{
		StartSlideIn();
		UpdateSelection();
	}

	void MenuSelector::OnUpdate()
	{
		if (m_buttons.empty())
		{
			return;
		}

		if (m_input->Chack(MenuInput::Up))
		{
			if (m_selectIndex > 0)
			{
				--m_selectIndex;

				UpdateSelection();
			}
		}

		if (m_input->Chack(MenuInput::Down))
		{
			if (m_selectIndex <
				static_cast<int>(m_buttons.size()) - 1)
			{
				++m_selectIndex;

				UpdateSelection();
			}
		}

		if (m_input->Chack(MenuInput::Decision))
		{
			auto scene = App::GetApp()->GetScene<Scene>();

			PostEvent(
				0.0f,
				GetThis<ObjectInterface>(),
				scene,
				m_buttons[m_selectIndex].EventName
			);
		}
	}

	void MenuSelector::StartSlideIn()
	{
		for (auto& button : m_buttons)
		{
			auto ui = button.UI.lock();

			if (!ui)
			{
				continue;
			}

			ui->SetTargetPosition(
				button.Position
			);
		}
	}


	const Vec2 MenuSelector::FRAME_OFFSET = Vec2(-0.0f, -0.0f);

	void MenuSelector::UpdateSelection()
	{
		if (m_buttons.empty())
		{
			return;
		}

		if (m_selectIndex < 0)
		{
			return;
		}

		if (m_selectIndex >= static_cast<int>(m_buttons.size()))
		{
			return;
		}

		auto frame = m_selectFrame.lock();
		frame->SetDrawLayer(1);
		if (!frame)	
		{
			return;
		}

		auto target = m_buttons[m_selectIndex].UI.lock();

		if (!target)
		{
			return;
		}

		auto targetPos = target->GetComponent<Transform>()->GetPosition();

		frame->GetComponent<Transform>()->SetPosition
		(targetPos + Vec3(FRAME_OFFSET.x, FRAME_OFFSET.y, 0.0f));

		for (size_t i = 0; i < m_buttons.size(); ++i)
		{
			auto button = m_buttons[i].UI.lock();


			if (!button)
			{
				continue;
			}

			button->SetSelected(
				i == static_cast<size_t>(m_selectIndex)
			);
		}
	}
}
//end basecross

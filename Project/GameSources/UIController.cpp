/*!
@file Sprite.cpp
@brief スプライト実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {
	//--------------------------------------------------------------------------------------
	//	class InputManager : public GameObject;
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

	void MenuSelector::AddButton(const wstring& texture,const wstring& evventName)
	{
		OutputDebugStringW(L"AddButton\n");
		MenuButtion data;

		data.TextureKey = texture;
		data.EventName = evventName;

		const float startY = -200.0f;
		const float offsetY = 150.0f;

		float y = startY + static_cast<float>(m_buttons.size()) * offsetY;
		auto ui = GetStage()->AddGameObject<AnimUI>(texture, true, Vec2(150.0f, 50.0f), Vec2(350.0f, y));
	
		data.UI = ui;

		m_buttons.push_back(data);
	}

	void MenuSelector::OnCreate()
	{
		m_input = GetStage()->AddGameObject<InputManager>();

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
			--m_selectIndex;

			if (m_selectIndex < 0)
			{
				m_selectIndex = static_cast<int>(m_buttons.size()) - 1;
			}

			UpdateSelection();
		}

		if (m_input->Chack(MenuInput::Down))
		{
			++m_selectIndex;

			if (m_selectIndex >= static_cast<int>(m_buttons.size()))
			{
				m_selectIndex = 0;
			}
			UpdateSelection();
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

	void MenuSelector::UpdateSelection()
	{
		for (size_t i = 0; i < m_buttons.size(); ++i)
		{
			auto ui =
				m_buttons[i].UI.lock();

			if (!ui)
			{
				continue;
			}
		}
	}
}
//end basecross

/*!
@file Contorler.h
@brief UIのコントローラ
*/

#pragma once
#include "stdafx.h"
#include "AnimUI.h"
#include "StaticUI.h"

namespace basecross {

	enum class MenuInput
	{
		Up,
		Down,
		Decision
	};

	struct MenuButtion
	{
		wstring TextureKey;
		wstring EventName;

		weak_ptr<AnimUI> UI;
	};

	//--------------------------------------------------------------------------------------
	//	class InputManager : public GameObject;
	//--------------------------------------------------------------------------------------
	class InputManager : public GameObject
	{
	public:
		InputManager(const shared_ptr<Stage>& stage) :
			GameObject(stage){}

		bool Chack(MenuInput input) const;
	};

	//--------------------------------------------------------------------------------------
	//	class MenuSelector : public GameObject;
	//--------------------------------------------------------------------------------------

	class MenuSelector : public GameObject
	{
	private:
		vector<MenuButtion> m_buttons;

		int m_selectIndex = 0;

		shared_ptr<InputManager> m_input;
		weak_ptr<StaticUI> m_selectFrame;

		static const Vec2 FRAME_OFFSET;

	public:
		MenuSelector(const shared_ptr<Stage>& stage):
			GameObject(stage),
			m_selectIndex(0)
		{}

		void OnCreate() override;
		void OnUpdate() override;

		void AddButton(
			const wstring& texture,
			const wstring& evventName
		);

		void InitializeMenu();

	private:
		void UpdateSelection();
	};

}
//end basecross

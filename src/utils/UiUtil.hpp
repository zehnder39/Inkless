#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window.hpp>
#include <functional>

#include "src/Utils/Constants.hpp"

using namespace sf;
using namespace std;

extern Font font;


struct Button
{
	Text text = Text(font, "Button", 1);
	RectangleShape box;
	Color buttonColor = Constants::Ui::buttonColor1;
	Color hoveredColor = Constants::Ui::buttonColor2;
	Vector2f localCenterOffset;

	bool checkOnBox();
	void draw();
	function<void()> action = [] {};
	Button();
	Button(Text txt, float x, float y);
	Button(Text txt, Vector2f xy);
	void setGlobalPosition();
};

struct IconButton
{
	string textureName;
	RectangleShape box;
	Color buttonColor = Constants::Ui::buttonColor1;
	Color hoveredColor = Constants::Ui::buttonColor2;

	function<void()> action = [] {};

	void draw();
	bool checkOnBox();

	IconButton() = default;
	IconButton(string texName, float x, float y);
	IconButton(string texName, Vector2f xy);
};

struct TextBox
{
	Text placeholderText = Text(font, "Type here dumbass..", 1);
	RectangleShape box;
	Color boxColor;
	string text;
	Vector2f localCenterOffset;

	bool onlyInt = false;
	bool selected = false;


	bool checkOnBox();
	void draw();
	void write();
	void setGlobalPosition();

	TextBox();
	TextBox(float x, float y, string placeholderTxt, int charSize);
	TextBox(Vector2f xy, string placeholderTxt, int charSize);
};
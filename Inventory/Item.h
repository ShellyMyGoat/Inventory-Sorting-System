/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : Item.h
Description : 'Item' node header file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#pragma once
#include <string>

enum ItemType
{
	Weapon,
	Armor,
	Consumable,
	Utility,
	Other
};

class Item
{
protected:
	int id;
	std::string name;
	ItemType itemType;
	int quantity;
	float price;

	Item* prevItem;
	Item* nextItem;

public:
	Item(int _id, const std::string& _name, ItemType _itemType,
			float _price, int _quantity);
	~Item();
	Item& operator=(const Item& _other);

	int GetID() const;
	void SetID(int _id);

	const std::string& GetName() const;
	void SetName(const std::string& _name);

	ItemType GetItemType() const;
	std::string PrintItemType() const;
	void SetItemType(ItemType _itemType);

	float GetPrice() const;
	void SetPrice(float _value);

	int GetQuantity() const;
	void SetQuantity(int _quantity);

	Item* GetPrevItem() const;
	void SetPrevItem(Item* _prev);

	Item* GetNextItem() const;
	void SetNextItem(Item* _next);
};

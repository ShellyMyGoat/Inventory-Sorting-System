/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : Item.cpp
Description : 'Item' node definitions .cpp file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#include "Item.h"

Item::Item(int _id, const std::string& _name, ItemType _itemType, float _price, int _quantity)
			: id(_id), name(_name), itemType(_itemType), price(_price), quantity(_quantity),
				prevItem(nullptr), nextItem(nullptr)
{}

Item::~Item()
{
	// 'Inventory' doubly linked list handles item memory clearing
	// No need to delete prev/next item here
	prevItem = nullptr;
	nextItem = nullptr;
}

Item& Item::operator=(const Item& _other)
{
	if (this == &_other) { return *this; }

	// Copy over member variables safely *--
	this->id = _other.id;
	this->name = _other.name;
	this->itemType = _other.itemType;
	this->quantity = _other.quantity;
	this->price = _other.price;

	// 'prevItem' and 'nextItem' are kept the same
	// so their positions within the doubly linked list
	// are kept the same *--

	return *this;
}


int Item::GetID() const
{
	return id;
}

void Item::SetID(int _key)
{
	id = _key;
}


const std::string& Item::GetName() const
{
	return name;
}

void Item::SetName(const std::string& _name)
{
	name = _name;
}


ItemType Item::GetItemType() const
{
	return itemType;
}

std::string Item::PrintItemType() const
{
	switch (itemType)
	{
	case (ItemType::Armor):
		return "Armor";
		break;
	case (ItemType::Consumable):
		return "Consumable";
		break;
	case (ItemType::Weapon):
		return "Weapon";
		break;
	case (ItemType::Utility):
		return "Utility";
		break;
	default:
		return "Other";
		break;
	}
}

void Item::SetItemType(ItemType _itemType)
{
	itemType = _itemType;
}


float Item::GetPrice() const
{
	return price;
}

void Item::SetPrice(float _price)
{
	price = _price;
}


int Item::GetQuantity() const
{
	return quantity;
}

void Item::SetQuantity(int _quantity)
{
	quantity = _quantity;
}


Item* Item::GetPrevItem() const
{
	return prevItem;
}

void Item::SetPrevItem(Item* _prev)
{
	prevItem = _prev;
}


Item* Item::GetNextItem() const
{
	return nextItem;
}

void Item::SetNextItem(Item* _next)
{
	nextItem = _next;
}

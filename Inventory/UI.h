/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : UI.h
Description : 'UI' interface header file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#pragma once
#include "Inventory.h"
#include "QuickSort.h"

enum SearchType
{
	New,
	Overwrite
};

enum ItemOptionType
{
	Delete,
	Edit
};

class UI
{
private:
	void DisplayInventory();
	void SortInventory();
	void AddItem();
	void DeleteItem();
	void EditItem();
	void LoadInventory();
	void SaveInventory();
	void ExitProgram();

	int GetMenuOptionSelect();
	int GetSortOptionSelect();
	int GetItemOptionSelect(ItemOptionType _itemOptionType);

	void DeleteItemByName();
	void DeleteItemByID();
	void EditItemByName();
	void EditItemByID();

	std::string GetName(SearchType _searchType);
	ItemType GetItemType();
	float GetPrice();
	int GetQuantity();
	int GetID(SearchType _searchType);
	int GetInventoryPosition();

public:
	Inventory inventory;

	UI();
	~UI() = default;

	void DisplayUI();
};

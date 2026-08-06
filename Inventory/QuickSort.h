/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : QuickSort.h
Description : 'QuickSort' algorithm header file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#pragma once
#include "Item.h"
#include "Inventory.h"

#include <string>

enum SortType
{
	Ascending,
	Descending
};

class QuickSort
{
private:
	static void SwapItems(Item* _itemA, Item* _itemB);
	static Item* Partition(Item* _firstItem, Item* _lastItem,
							bool(*_compare)(Item*, Item*), SortType _sortType);

	static void Sort(Item* _firstItem, Item* _lastItem,
				bool (*_compare)(Item*, Item*), SortType _sortType);

	static bool CompareByName(Item* _itemA, Item* _itemB);
	static bool CompareByItemType(Item* _itemA, Item* _itemB);
	static bool CompareByID(Item* _itemA, Item* _itemB);
	static bool CompareByPrice(Item* _itemA, Item* _itemB);
	static bool CompareByQuantity(Item* _itemA, Item* _itemB);

public:
	static void SortByNameAsc(Inventory& _inventory);
	static void SortByNameDes(Inventory& _inventory);

	static void SortByItemTypeAsc(Inventory& _inventory);
	static void SortByItemTypeDes(Inventory& _inventory);

	static void SortByIDAsc(Inventory& _inventory);
	static void SortByIDDes(Inventory& _inventory);

	static void SortByPriceAsc(Inventory& _inventory);
	static void SortByPriceDes(Inventory& _inventory);

	static void SortByQuantityAsc(Inventory& _inventory);
	static void SortByQuantityDes(Inventory& _inventory);
};

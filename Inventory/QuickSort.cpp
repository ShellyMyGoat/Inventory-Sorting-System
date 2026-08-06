/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : QuickSort.cpp
Description : 'QuickSort' algorithm definitions .cpp file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#include "QuickSort.h"
#include "StringFormatter.h"

void QuickSort::SwapItems(Item* _itemA, Item* _itemB)
{
	// Copy assignment operator created for 'Item' class *--
	// Simple item copy swap *--
	Item tempItem = *_itemA;
	*_itemA = *_itemB;
	*_itemB = tempItem;
}

Item* QuickSort::Partition(Item* _firstItem, Item* _lastItem,
							bool(*_compare)(Item*, Item*), SortType _sortType)
{
	// Don't partition if items don't exist *--
	if (_firstItem == nullptr || _lastItem == nullptr) { return nullptr; }

	Item* pivotItem = _lastItem;
	Item* i = _firstItem->GetPrevItem();

	if (_sortType == SortType::Ascending)
	{
		for (Item* j = _firstItem; j != _lastItem; j = j->GetNextItem())
		{
			if (_compare(j, pivotItem))
			{
				// Increment 'i' *--
				i = (i == nullptr) ? _firstItem : i->GetNextItem();

				// Swap 'i' and 'j' items *--
				QuickSort::SwapItems(i, j);
			}
		}
	}
	else if (_sortType == SortType::Descending)
	{
		for (Item* j = _firstItem; j != _lastItem; j = j->GetNextItem())
		{
			if (!_compare(j, pivotItem))
			{
				// Increment 'i' *--
				i = (i == nullptr) ? _firstItem : i->GetNextItem();

				// Swap 'i' and 'j' items *--
				QuickSort::SwapItems(i, j);
			}
		}
	}

	// Increment 'i' *--
	i = (i == nullptr) ? _firstItem : i->GetNextItem();

	// Final swap *--
	QuickSort::SwapItems(i, _lastItem);
	return i;
}


void QuickSort::Sort(Item* _firstItem, Item* _lastItem,
						bool (*_compare)(Item*, Item*), SortType _sortType)
{
	// Don't try to sort IF list is empty/only one item exists *--
	if (_firstItem == nullptr || _lastItem == nullptr || _firstItem == _lastItem ||
		_firstItem == _lastItem->GetNextItem())
	{
		return;
	}

	// QUICKSORT PARTITION... *--
	Item* pivotItem = QuickSort::Partition(_firstItem, _lastItem, _compare, _sortType);
	
	// Sort left subset of items that are < 'pivotItem'
	// IF left subset contains more than one item *--
	if (pivotItem != nullptr)
	{
		Item* prevPivotItem = pivotItem->GetPrevItem();

		if (prevPivotItem != nullptr && prevPivotItem->GetPrevItem() != nullptr)
		{
			QuickSort::Sort(_firstItem, prevPivotItem, _compare, _sortType);
		}
	}

	// Sort right subset of items that are > 'pivotItem'
	// IF right subset contains more than one item *--
	if (pivotItem != nullptr)
	{
		Item* nextPivotItem = pivotItem->GetNextItem();

		if (nextPivotItem != nullptr && nextPivotItem->GetNextItem() != nullptr)
		{
			QuickSort::Sort(nextPivotItem, _lastItem, _compare, _sortType);
		}
	}
}


void QuickSort::SortByNameAsc(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByName,
		SortType::Ascending);
}

void QuickSort::SortByNameDes(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByName,
		SortType::Descending);
}

void QuickSort::SortByItemTypeAsc(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByItemType,
		SortType::Ascending);
}

void QuickSort::SortByItemTypeDes(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByItemType,
		SortType::Descending);
}

void QuickSort::SortByIDAsc(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByID,
		SortType::Ascending);
}

void QuickSort::SortByIDDes(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByID,
		SortType::Descending);
}

void QuickSort::SortByPriceAsc(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByPrice,
		SortType::Ascending);
}

void QuickSort::SortByPriceDes(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByPrice,
		SortType::Descending);
}

void QuickSort::SortByQuantityAsc(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByQuantity,
		SortType::Ascending);
}

void QuickSort::SortByQuantityDes(Inventory& _inventory)
{
	Item* firstItem = _inventory.GetHead();
	Item* lastItem = _inventory.GetTail();

	QuickSort::Sort(firstItem, lastItem, QuickSort::CompareByQuantity,
		SortType::Descending);
}


bool QuickSort::CompareByName(Item* _itemA, Item* _itemB)
{
	std::string itemAName =	StringFormatter::NormalizeString(_itemA->GetName());
	std::string itemBName = StringFormatter::NormalizeString(_itemB->GetName());

	return itemAName < itemBName;
}

bool QuickSort::CompareByItemType(Item* _itemA, Item* _itemB)
{
	return _itemA->GetItemType() < _itemB->GetItemType();
}

bool QuickSort::CompareByID(Item* _itemA, Item* _itemB)
{
	return _itemA->GetID() < _itemB->GetID();
}

bool QuickSort::CompareByPrice(Item* _itemA, Item* _itemB)
{
	return _itemA->GetPrice() < _itemB->GetPrice();
}

bool QuickSort::CompareByQuantity(Item* _itemA, Item* _itemB)
{
	return _itemA->GetQuantity() < _itemB->GetQuantity();
}

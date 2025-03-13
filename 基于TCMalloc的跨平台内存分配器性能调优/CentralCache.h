#pragma once

#include "Common.h"

// 单例模式
class CentralCache
{
public:
	static CentralCache* GetInstance()
	{
		return &_sInst;
	}

	// 获取一个非空的span
	Span* GetOneSpan(SpanList& list, size_t byte_size);

	// 从中心缓存获取一定数量的对象给thread cache
	size_t FetchRangeObj(void*& start, void*& end, size_t batchNum, size_t size);

	// 将一定数量的对象释放到span跨度
	void ReleaseListToSpans(void* start, size_t byte_size);
private:
	SpanList _spanLists[NFREELIST];

private:
	CentralCache()
	{}

	CentralCache(const CentralCache&) = delete;

	static CentralCache _sInst;
};


//#                      d * ##$.
//# zP"""""$e.           $"    $o
//#4$       '$          $"      $
//#'$        '$        J$       $F
//# 'b        $k       $>       $
//#  $k        $r     J$       d$
//#  '$         $     $"       $~
//#   '$        "$   '$E       $
//#    $         $L   $"      $F ...
//#     $.       4B   $      $$$ * """*b
//#     '$        $.  $$     $$      $F
//#      "$       R$  $F     $"      $
//#       $k ? $ u * dF.$
//#       ^$.      $$"     z$      u$$$$e
//#        #$b             $E.dW@e$"    ?$
//#         #$           .o$$# d$$$$c    ?F
//#          $.d$$#" . zo$>   #$r .uF
//#          $L.u$ * "      $&$$$k   .$$d$$F
//#           $$"            ""^"$$$P"$P9$
//#          JP.o$$$$u:$P $$
//#          $          ..ue$"      ""  $"
//#         d$          $F              $
//#         $$     ....udE             4B
//#          #$    """"` $r            @$
//#           ^$L        '$            $F
//#             RN        4N           $
//#              *$b                  d$
//#               $$k                 $F
//#               $$b                $F
//#                 $""               $F
//#                 '$                $
//#                  $L               $
//#                  '$               $
//#                   $               $
//#

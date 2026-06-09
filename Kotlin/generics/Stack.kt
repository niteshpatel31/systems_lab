class Node<T>(var data: T) {
  var next: Node<T>? = null
}

class Stack<T> {
  var head: Node<T>? = null

  constructor(data: T) {
    push(data)
  }

  fun push(data: T) {
    val temp = Node<T>(data)
    if (head == null) head = temp
    else {
      temp.next = head
      head = temp
    }
  }

  fun pop() {
    if (head != null) head = head?.next else println("Stack UnderFlow")
  }

  fun peek(): T? {
    return head?.data
  }

  fun printStack() {
    var temp = head
    while (temp != null) {
      println("${temp.data}\n  |\n  v ")
      temp = temp.next
    }
    println("null")
  }
}

fun main() {
  val ll = Stack("fuck")
  ll.push("sex")
  ll.push("anal")
  ll.push("blowjob")
  ll.push("pussylicking")
  ll.printStack()
}

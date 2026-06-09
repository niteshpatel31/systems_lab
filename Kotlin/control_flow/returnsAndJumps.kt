fun java(val x:String = "lsp"){
  println("$x: is'nt working");
}

fun jar(val x:String = "fuck"){
  println(x)
}




fun main() {
  jar()
  for (i in 1..12) {
    println("66 * $i = ${66 * i}")
    if(i==10) break
  }
}


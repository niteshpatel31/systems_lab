class Student(public var name:String, public var rollNo:Int, public var subject:String){
  fun getName():String{return this.name}
  fun getRollNo():Int{return this.rollNo}
  fun getSubject():String{return this.subject}
}

fun main(Args:Array<String>):Int{
  if(Args.size >= 3L){
    var student = Student(Args[0], Args[1].toInt(), Args[2])
    println("Student name : ${student.getName()}")
    println("Student rollNo : ${student.getRollNo()}")
    println("Student subject : ${student.getSubject()}")
  }

  return 0
}

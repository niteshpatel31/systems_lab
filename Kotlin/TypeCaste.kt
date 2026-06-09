class Object {
    var some: String = ""
    var next: Int = 0

// as : keywords is fucking useless it does nothing rather to use  methods provided by the API's

    fun get(
        data: Any,
        value: Any,
    ) {
        next = data.toString().toInt()
        some = value.toString()
    }

    fun print() {
        println("some : $some, next : $next")
    }
}

fun main() {
    var obj: Object = Object()
    obj.get("12234", 123)
    obj.print()
}

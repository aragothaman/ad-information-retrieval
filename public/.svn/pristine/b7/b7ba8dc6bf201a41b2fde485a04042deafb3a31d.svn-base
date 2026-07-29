$(document).ready(function() {
  document.cookie = "user=metoo";
  document.cookie = "preference=kekse";
  $("#heading").html("My third search engine");
  $("#query").keyup(function() {
    var query = $("#query").val();
    console.log(query);
    var host = window.location.hostname;
    // var host = "etna.informatik.uni-freiburg.de"
    var port = window.location.port;
    var url = "http://" + host + ":" + port + "/?q=" + query;
    $.get(url, function(result) {
      $("#query_div").html("Query: " + query);
      $("#result_div").html("Result: " + result);
    })
  })
})
// Raw JavaScript from the beginning, to see how cumbersome it is.
// setTimeout(myFunction, 0);
// function myFunction() {
//   document.getElementById("heading").innerHTML = "My second search engine";
// }
